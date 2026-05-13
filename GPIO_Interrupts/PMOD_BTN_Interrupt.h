/**
 * @file PMOD_BTN_Interrupt.h
 *
 * @brief Header file for the PMOD_BTN_Interrupt driver.
 *
 * This file contains the function definitions for the PMOD_BTN_Interrupt driver.
 * It interfaces with the PMOD BTN module. The following pins are used:
 *  - PMOD BTN0 (PA2)
 *  - PMOD BTN1 (PA3)
 *  - PMOD BTN2 (PA4)
 *  - PMOD BTN3 (PA5)
 *
 * It configures the pins to trigger interrupts on rising edges.
 * The PMOD BTN push buttons operate in an active high configuration.
 *
 * @author William Chavez
 */


#include "TM4C123GH6PM.h"
#include <stdint.h>

// Declare a pointer to the user-defined task
extern void (*PMOD_BTN_Task)(uint8_t pmod_btn_state);

/**
 * @brief Initializes interrupts for PMOD BTN push buttons
 *
 * Configures PA2-PA5 as GPIO inputs with internal pull-down resistors enabled.
 * Enables rising-edge triggered interrupts with priority level 3
 *
 * @param None
 *
 * @return None
 */
void PMOD_BTN_Interrupt_Init(void(*task)(uint8_t));

/**
 * @brief Reads the PMOD BTN button states.
 *
 * Reads PA2 - PA5 and returns a 4 bit value
 * bit0 = PA2, bit1 = PA3, bit2 = PA4, bit3 = PA5
 *
 * @param None
 *
 * @return 4 bit value
 */
uint8_t PMOD_BTN_Read(void);

/**
 * @brief ISR for GPIO Port A (PMOD BTN).
 *
 * Checks if PA2 - PA5 triggered the interrupt
 *
 * @param None
 *
 * @return None
 */
void GPIOA_Handler(void);

