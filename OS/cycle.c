#include "Cycle.h"
#include "main.h"
#include <stdint.h>

static uint32_t s_frame_count = 0U;

void cycle_init(void)
{
    s_frame_count = 0U;
}

void cycle_schedule(void)
{
    //mode_manager_step();
    
    if(s_frame_count % 5U == 0)
    {
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
    }
    if(s_frame_count % 10U == 0)
    {
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
    }

    s_frame_count = (s_frame_count + 1U) % 50U;
}
