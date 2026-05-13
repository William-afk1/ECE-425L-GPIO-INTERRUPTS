/**
 * @file main.c
 *
 * @brief Main source code for the GPIO_Interrupts program.
 *
 * This file contains the main entry point and function definitions for the GPIO_Interrupts program.
 * It interfaces with the following:
 *  - User LED (RGB) Tiva C Series TM4C123G/vvdddddddddc LaunchPad
 *  - EduBase Board LEDs (LED0 - LED3)
 *  - EduBase Board Push Buttons (SW2 - SW5)
 *  - PMOD BTN (4 User Push Buttons)
 *
 * @author William Chavez
 */

#include "TM4C123GH6PM.h"
#include "GPIO.h"
#include "EduBase_Button_Interrupt.h"
#include "PMOD_BTN_Interrupt.h"

void PMOD_BTN_Int_Handler(uint8_t pmod_btn_status);
void Edu_BTN_Int_Handler(uint8_t edubase_button_status);

static uint8_t counter = 0;

int main(void)
{
    // Initialize the LEDs on the EduBase board (Port B)
    EduBase_LEDs_Init();

    // Initialize the push buttons on the EduBase Board (SW2 and SW3)
    EduBase_Button_Interrupt_Init(&Edu_BTN_Int_Handler);

    // Initialize LaunchPad RGB LED (Port F) so PF3 toggle works
    RGB_LED_Init();

    // Initialize the push buttons on the PMOD BTN (PA2-PA5)
    PMOD_BTN_Interrupt_Init(&PMOD_BTN_Int_Handler);
	
	while(1)
	{
		

	}
}

/**
	* @brief
	* 
	* @param
	* 
	* @return
	*/
void Edu_BTN_Int_Handler(uint8_t edubase_button_status) 
{
	switch(edubase_button_status)
	{
		// SW3 (PD2) is pressed 
		case 0x04:
		{
			if (counter >= 15)
			{
				counter = 0; 
			} 
			else 
			{
				counter = counter + 1;
			} 
			break;
		}
		
		// SW2 (PD3) is pressed 
		case 0x08:
		{
			if (counter <= 0)
			{
				counter = 15;
			} 
			else 
			{
				counter = counter - 1;
			}
			break;
		}
		
		default:
		{
			break; 
		}
	}
	EduBase_LEDs_Output(counter);
}

void PMOD_BTN_Int_Handler(uint8_t pmod_btn_status)
{
    switch(pmod_btn_status)
    {
        // BTN0 (PA2) pressed -> bit0 = 1
        case 0x01:
        {
            if (counter >= 15) counter = 0;
            else counter = counter + 1;
            break;
        }

        // BTN1 (PA3) pressed -> bit1 = 1
        case 0x02:
        {
            if (counter <= 0) counter = 15;
            else counter = counter - 1;
            break;
        }

        // BTN2 (PA4) pressed -> bit2 = 1
        case 0x04:
        {
            counter = 0;
            break;
        }

        // BTN3 (PA5) pressed -> bit3 = 1
        case 0x08:
        {
            GPIOF->DATA ^= 0x08;   // toggle PF3 (green)
            break;
        }

        default:
        {
            break;
        }
    }

    EduBase_LEDs_Output(counter);
}