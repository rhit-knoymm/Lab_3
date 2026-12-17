 /*
 * MAIN Generated Driver File
 * 
 * @file main.c
 * 
 * @defgroup main MAIN
 * 
 * @brief This is the generated driver implementation file for the MAIN driver.
 *
 * @version MAIN Driver Version 1.0.2
 *
 * @version Package Version: 3.1.2
 * 
 * @date 2025-09-01
 *       - Added assembly linking declarations and function call code.
*/

/*
 [2025] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/
/*
    Name: Mason Knoy
    Last modified: 12/16/2026
    Decription: Uses switches to turn on LEDs
*/
#include "mcc_generated_files/system/system.h"

#include "switch_driver.S"
/*!
 * @brief Initializes Port D pins to drive LEDs
 * @details Configure Port D pins 4 to 7 as digital outputs 
 */

    movlw   LED_CLEAR_BITMASK   ; load W with bitmask to clear upper 4 bits
    banksel LATD            ; set Bank Select value for LATx registers (bank 01)
    andwf   LATD, f, b      ; bitwise-AND W with LATD and store result in LATD
    
    movlw LED_CLEAR_BITMASK ; setting up the top 4 bits to be output
    banksel TRISD
    andwf TRISD, f, b
    
    movlw LED_CLEAR_BITMASK ; setting up the top 4 bits to be push-pull
    banksel ODCOND
    andwf ODCOND, f, b
    
extern void ledInit(void);

/*!
 * @brief Initializes Port B pins to read active-low switches
 * @details Configure Port B pins 0 to 3 as digital inputs with internal pull-up 
 */

extern void swInit(void);

/*!
 * @brief Read switches on Port B
 * @details Reads value on Port B pins 0 to 3 and returns value in lower 4 bits
 *          representing state of all four switches
 * @return  Single byte with lower 4 bits representing state of four switches,
 *          where 0 indicates not pressed and 1 indicates pressed
 */
extern uint8_t readSW(void);

/*!
 * @brief Output value on LEDs
 * @details Writes 4-bit value to upper 4 pins of Port D (LEDs)
 * @param   1 byte integer with desired output in lower 4 bits
 */
extern void writeLED(uint8_t ledOutput);

/*
    Main application
*/

int main(void)
{
    SYSTEM_Initialize();    // provided by MCC-generated code

    ledInit();      // initialize Port D for LEDs
    swInit();       // initialize Port B for switch inputs

    while(1)
    {
        writeLED(readSW());     // read switches and update LED output to match
    }    
}
