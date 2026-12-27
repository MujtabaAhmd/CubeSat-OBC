#include "mode_mng.h"
#include <stdbool.h>

static Mode_t s_current_mode = MODE_IDLE;
static bool s_commisioned = false;
static bool s_transition_pending = false;
static Mode_t s_requested_mode = MODE_IDLE;

void mode_mng_init(void) {
    // Initialization code for mode management
    Mode_t initial_mode = MODE_IDLE;
    if (!s_commisioned) {
        s_current_mode = initial_mode; // Set to idle mode if first time startings

        // Add code to save commissioned var to non-volatile memory

    }
    else {
        s_current_mode = MODE_SAFE; // Set to safe mode if satellite restarts after commissioning
    }
}

bool mode_mng_request(Mode_t requested_mode){
    if ((unsigned int)requested_mode >= MODE_COUNT)
    {
        return false;
    }

    if (s_transition_pending)
    {
        return false;
    }

    s_requested_mode = requested_mode;

    s_transition_pending = true;

    return true;
}

void mode_mng_update(void) {

    if (s_transition_pending)
    {
        if (mode_transition_allowed(s_current_mode,
                                    s_requested_mode))
        {
            s_current_mode = s_requested_mode;
        }

        s_transition_pending = false;
    }

    // Fault Detection

    // Mode Transition Handling


}