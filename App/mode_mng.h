#ifndef MODE_MNG_H
#define MODE_MNG_H

#include "modes_config.h"
#include <stdbool.h>

/* Public function prototypes -----------------------------------------------*/

/**
 * @brief Initializes the satellite mode manager.
 */
void mode_mng_init(void);

/**
 * @brief Executes mode-dependent application functions.
 *
 * @param[in] frame Current software cycle frame.
 */
void mode_mng_update(void);

/**
 * @brief Returns the current satellite mode.
 *
 * @return Current operating mode.
 */
Mode_t mode_mng_get_mode(void);

/**
 * @brief Requests a satellite mode transition.
 *
 * @param[in] requested_mode Target operating mode.
 *
 * @return true if the request was accepted for evaluation.
 */
bool mode_mng_request(Mode_t requested_mode);

#endif /* MODE_MNG_H */