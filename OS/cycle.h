/**
 * @file    Cycle.h
 * @brief   Public interface for the OBC software cycle scheduler.
 *
 * @details
 * This module provides functions for initializing and executing
 * the cyclic scheduler of the On-Board Computer (OBC).
 *
 * The scheduler executes application functions at predefined
 * frame intervals using a cyclic frame counter.
 *
 * @note
 * The execution period of the scheduler is controlled externally
 * by the SwCycle FreeRTOS task.
 *
 * @warning
 * This module is non-reentrant and must be accessed from a
 * single execution context.
 */

#ifndef OS_CYCLE_H
#define OS_CYCLE_H

/* Public function prototypes -----------------------------------------------*/

/**
 * @brief Initializes the software cycle scheduler.
 *
 * @details
 * Resets the internal frame counter to zero, establishing
 * the starting frame of the scheduling sequence.
 *
 * @post The next scheduler execution begins at frame zero.
 *
 * @note Call during software initialization before entering
 *       the periodic execution loop.
 */
void cycle_init(void);

/**
 * @brief Executes one frame of the software cycle.
 *
 * @details
 * Evaluates the current frame counter and executes the
 * operations scheduled for that frame.
 *
 * The frame counter is incremented after execution and
 * wraps around after 50 frames.
 *
 * @pre The scheduler has been initialized using cycle_init().
 *
 * @post The frame counter advances to the next frame.
 *
 * @par Execution context
 * SwCycle FreeRTOS task.
 *
 * @par Execution frequency
 * Determined by the calling task.
 *
 * @par Reentrancy
 * Non-reentrant.
 *
 * @see cycle_init
 */
void cycle_schedule(void);

#endif /* OS_CYCLE_H */