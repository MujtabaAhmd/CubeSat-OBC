/**
 * @file    Cycle.c
 * @brief   Implementation of the OBC software cycle scheduler.
 *
 * @details
 * Implements a frame-based cyclic scheduler using a modulo
 * counter to execute operations at predefined intervals.
 *
 *
 * @note
 * The scheduling sequence repeats every 50 frames.
 */

/* Includes -----------------------------------------------------------------*/

#include "Cycle.h"
#include "main.h"
#include "mode_mng.h"
#include "timing_config.h"
#include <stdint.h>

/* Private variables --------------------------------------------------------*/

/**
 * @brief Current frame number of the cyclic scheduler.
 *
 * @details
 * Incremented once per invocation of cycle_schedule().
 * The counter wraps around after frame 49 to begin
 * a new scheduling sequence.
 *
 * @par Valid range
 * 0 to 49.
 *
 * @note Accessible only within this translation unit.
 */
static uint32_t s_frame_count = 0U;

/* Public functions ---------------------------------------------------------*/

/**
 * @brief Resets the scheduler to its initial frame.
 */
void cycle_init(void)
{
    s_frame_count = 0U;
}

/**
 * @brief Dispatches operations scheduled for the current frame.
 */
void cycle_schedule(void)
{
    /* Mode management will execute at the start of each frame. */
    mode_mng_update();
    mode_mng_get_mode();

    /* Toggle the green LED every five frames. */
    if (s_frame_count % HK_INTERVAL_FRAMES == HK_OFFSET_FRAMES)
    {
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
    }

    /* Toggle the orange LED every ten frames. */
    if (s_frame_count % ADCS_INTERVAL_FRAMES == ADCS_OFFSET_FRAMES)
    {
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
    }

    /* Advance the frame counter and restart after 50 frames. */
    s_frame_count = (s_frame_count + 1U) % 10U;
}