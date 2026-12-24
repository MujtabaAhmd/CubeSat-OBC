# Disc-firmware · PK-Trailblazer OBC

Disc-firmware is the FreeRTOS firmware for the CubeSat onboard computer (OBC). Development starts on the STM32F407 Discovery board. The flight target is the custom STM32H753 OBC. Both targets should run the same mission logic.

**Project status** — This guide defines the proposed source layout and coding conventions for the cyclic firmware. The CubeMX project and subsystem implementations have yet to be added here. The examples describe interfaces and execution order. Flight timing, mode permissions and hardware integration remain open.

## Architecture

CubeMX creates one application task called `SwCycle`. It wakes periodically and calls `cyclic_scheduler_step()` once per frame. The scheduler selects the functions due in that frame. Each function performs a bounded amount of work and returns.

```text
CubeMX startup  →  SwCycle  →  cyclic_scheduler_step()
                                       │
                       ┌───────────────┴────────────────┐
                       ▼                                ▼
                Common operations                Mission operations
                Mode management                  Multispectral imaging
                Housekeeping, ADCS               Downlink
                Telemetry, storage, commands     Other mode-specific work
                       │                                │
                       └───────────────┬────────────────┘
                                       ▼
                         Board-independent driver API
                             magnetometer_read()
                                       │
                                       ▼
                          BSP for the selected target
                              SPI or I2C → HAL

Common  ·  Shared types, status codes and reusable helpers
Config  ·  Memory limits, cycle timing, mission settings and packet definitions
```

**Portability rule** — A change of SPI instance, chip-select pin or sensor bus belongs in the board support package (BSP). The ADCS algorithm should continue calling the same sensor interface. Keep HAL handles, pin names, RTOS waits and board selection outside `Applications/`.

## Repository layout

The tree shows the intended project root. Keep CubeMX output in its generated locations. The names under `Applications/`, `Common/`, `Config/`, `OS/` and `BSP/` belong to the firmware team.

```text
Disc-firmware/
├── README.md
├── Disc-firmware.ioc             CubeMX configuration for the development board
├── Core/                         Generated startup, main, GPIO and RTOS integration
├── Drivers/                      Vendor HAL and CMSIS
├── Middlewares/                  FreeRTOS and selected middleware
├── Applications/
│   ├── ModeManager/              Transition table, guards and current mode
│   ├── Housekeeping/             Health and power measurements
│   ├── ADCS/                     Attitude determination and control
│   ├── COMMS/                    Telemetry, telecommands and downlink
│   ├── Storage/                  Record preparation and storage requests
│   └── Mission/                  Mode-specific operations and payload sequencing
├── Common/
│   ├── obc_types.h               Shared data types
│   ├── obc_status.h              Return codes
│   ├── memory/                   Buffer and memory helpers
│   ├── cycle-timing/             Time conversions and frame helpers
│   └── mission/                  Shared mode and event types
├── Config/
│   ├── memory_config.h           Buffer capacities and memory limits
│   ├── timing_config.h           Frame period, service periods and offsets
│   ├── mission_config.h          Mission parameters and limits
│   └── packet_config.h           Packet identifiers and maximum lengths
├── OS/
│   ├── Scheduling-Cycle/
│   │   ├── cyclic_scheduler.c    Dispatch order and frame counter
│   │   └── cyclic_scheduler.h    Scheduler interface
│   └── sync/                     Queue and mutex implementations when needed
├── BSP/
│   ├── Inc/                      Public device interfaces
│   ├── Devices/                  Reusable device drivers
│   ├── F407_Discovery/           Prototype bus and GPIO bindings
│   └── H753_OBC/                 Flight bus and GPIO bindings
└── Tests/                        Host tests, driver fakes and target checks
```

### Choosing where code belongs

| Change | Location | Example |
|---|---|---|
| Change how often ADCS runs | `Config/timing_config.h` | ADCS period and frame offset |
| Decide whether ADCS is due now | `OS/Scheduling-Cycle/` | Compare frame number with period and offset |
| Change the control algorithm | `Applications/ADCS/` | Compute actuator commands |
| Add a sensor register conversion | `BSP/Devices/` | Convert raw samples to agreed units |
| Move the sensor to another bus | Selected BSP target | Bind the device to a different peripheral |
| Add a mode transition | `Applications/ModeManager/` | Validate an event and guard before changing mode |
| Share a mode identifier | `Common/mission/` | Define `satellite_mode_t` |
| Change a packet length limit | `Config/packet_config.h` | Bound a received payload before decoding |

Keep each value in one place. For example, `Config/` defines the cycle period and `Common/cycle-timing/` provides conversion functions. Keep kernel settings in CubeMX's `FreeRTOSConfig.h`. A compile-time configuration change requires a rebuild.

## From reset to the first frame

1. Generated `main.c` initializes the HAL, clocks and configured peripherals.
2. `osKernelInitialize()` initializes the kernel. `MX_FREERTOS_Init()` creates the configured RTOS objects, including `SwCycle`.
3. `osKernelStart()` hands execution to FreeRTOS. The generated `SwCycle` entry calls the project-owned cycle runner from a preserved user-code block.
4. The runner initializes devices and application state once, checks the results and establishes the initial mode according to the startup policy.
5. On each release the runner calls `cyclic_scheduler_step()`, records timing and blocks until the next absolute release with `osDelayUntil()`.

One cyclic application task can coexist with kernel and middleware tasks. Check the generated default task for USB host initialization before changing it. Keep the application loop out of `main.c` after scheduler startup.

### One pass through the cycle

The following C sketch shows the call order. The scheduler owns the frame counter. Each module receives the same mode for the duration of the frame.

```c
void cyclic_scheduler_step(void)
{
    mode_manager_step();
    const satellite_mode_t mode = mode_manager_get_mode();

    if (housekeeping_due(s_frame))
    {
        housekeeping_step();
    }

    if (adcs_due(s_frame))
    {
        adcs_step(mode);
    }

    telemetry_step(mode);
    storage_request_step(mode);
    telecommand_step();

    if (mission_work_permitted(mode))
    {
        mission_manager_step(mode);
    }

    health_monitor_step();
    s_frame = next_frame(s_frame);
}
```

The sketch omits status handling for readability. Each service must check whether work is due or pending and report failures to its owner. Functions called in sequence share the task's stack and priority. Only the outer task owns the repeating loop.

### Mode changes

The transition table answers **which mode may come next**. A separate permissions table answers **which operations may run in the current mode**. Keep both with the Mode Manager. The proposed modes are Commissioning, Idle, Downlink, Fail-Safe, Science, Double and OTA. Their exact permissions and transition guards await the mission table.

For example, if a command requests Idle during Science, `telecommand_step()` submits the request. The Mode Manager evaluates it at the next frame boundary. If shutdown takes several frames, inhibit new captures, advance camera shutdown in bounded steps and verify completion before committing the transition. Define a timeout and recovery action for failed shutdowns.

An urgent inhibit must reach the affected output before its deadline, even when the current mode has yet to change. Check inhibits before starting mission work. Fail-Safe may restrict common operations as well as payload work.

## Timing and background work

At **100 Hz**, one frame lasts **10 ms**. A **100 ms** frame would run at **10 Hz**. These are examples. Choose the base period from subsystem deadlines and measured execution times.

For a 10 ms frame, a 100 ms service runs every 10 frames. A 1 s service runs every 100 frames. Assign offsets to spread work across frames. Verify that the kernel tick can represent the frame period and that each service period fits the chosen schedule.

- **CAN reception** — A short interrupt handler captures the frame in a bounded buffer and records overflow. The cycle can process a limited number of frames per pass. If reception deadlines require a separate worker, budget its execution and use interrupt-safe RTOS calls at a permitted interrupt priority.
- **Storage** — Submit a record without waiting for queue space. Give queued requests a consumer, either a bounded storage service in the cycle or a separate worker. Define ownership, queue capacity and the response to a full queue.
- **Background tasks** — A lower-priority worker runs when higher-priority tasks block. If the cycle consumes the entire period, the worker can starve. Measure queue depth and worst-case service delay under sustained traffic.
- **Overruns** — Check the absolute wait result and measure completion against the deadline. Count late frames and record the active mode. Define whether to skip, resynchronize or enter recovery before flight testing.

A periodic wake-up fixes the intended frame release. Individual function start times still depend on earlier work. A requirement for fixed slots needs explicit offsets, budgets and overrun handling for each slot.

## Board-independent device interfaces

For a magnetometer, expose an interface such as the following in `BSP/Inc/magnetometer.h`. Define the sample type and status codes in shared headers. Document the coordinate frame, physical units, timestamp and handling of stale samples.

```c
obc_status_t magnetometer_init(void);
obc_status_t magnetometer_read(magnetometer_sample_t *p_sample);
```

ADCS requests a sample through this interface. The device driver interprets registers. The selected board binding performs SPI or I2C transfers. A host test can supply known samples through the same interface. If a transfer is still pending, return a documented status and let the caller continue.

Build one board binding per target. The F407 prototype uses SDIO and lacks native QUADSPI. Check SDMMC, quad transfers and DMA cache handling separately on the H753. Re-measure timing on the flight board.

## C conventions

| Item | Convention | Example |
|---|---|---|
| Source and matching header | Lowercase snake case | `mode_manager.c`, `mode_manager.h` |
| Module functions | Module prefix and action | `adcs_init()`, `adcs_step()` |
| Thread entry | `_task` suffix for project-owned functions | `software_cycle_task()` |
| Local variable | Include engineering units where relevant | `battery_voltage_mv` |
| File-private state | `static` with `s_` prefix | `s_current_mode` |
| Pointer parameter | `p_` prefix | `p_sample` |
| Structure or enum type | `_t` suffix | `satellite_mode_t` |
| Enum value or macro | Uppercase snake case | `MODE_SCIENCE`, `SW_CYCLE_PERIOD_MS` |
| RTOS objects | Descriptive suffix | `s_command_queue`, `s_spi_mutex` |

Use four spaces, braces on separate lines and include guards. Use fixed-width integers for packet fields and `size_t` for buffer lengths. Encode byte order explicitly. Keep private helpers and mutable state in the owning source file. Document public functions with inputs, outputs, units, error returns and maximum blocking time.

Prefer static allocation for long-lived objects. Functions in one sequential cycle need no mutex simply to call one another. For shared resources accessed by multiple tasks, place the mutex with the resource owner and expose a bounded operation. Keep native RTOS handles out of shared mission types.

## Integration checklist

- [✔️] Build the unmodified F407 CubeMX project and verify the RTOS interface and tick rate.
- [ ] Add the project source directories and header search paths in CubeIDE. Exclude the other board binding and host tests from the target build.
- [ ] Create `SwCycle` in CubeMX. Call the runner from its generated entry and check that regeneration preserves the call.
- [ ] Toggle a spare GPIO around one scheduler pass. Measure the release period, execution time and worst-case jitter.
- [ ] Test valid and rejected transitions, shutdown timeouts and urgent inhibits using simulated devices.
- [ ] Stress CAN reception and slow storage together. Record dropped frames, queue peaks, stack use and missed deadlines.
- [ ] Repeat timing and peripheral tests on the H753 before accepting flight budgets.

## Open decisions

Confirm the startup mode, transition guards, Double mode behaviour and Fail-Safe restrictions. Set the frame period, task deadlines, permitted interrupt work, queue limits and overrun policy. The planned priority-based firmware variant can reuse the application interfaces with a separate scheduler.
