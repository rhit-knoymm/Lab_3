; led_driver.S
; 
; @brief battery-level LEDs drivers
;
; @details Driver for battery-level LEDs connected to upper 4 pins of Port D. 
;           Function prototype declarations are located in main.
; @date 2026-01-10
; @author ndroid
; 

#include <xc.inc>

psect   ledfunc,local,class=CODE,reloc=2 ; PIC18 MUST use reloc instead of delta

;   define functions called by C source files as global (with _)
global _ledInit      ; extern of ledInit() function goes in the C source file
_ledInit:
    ; TODO  implement LED output init function for pins 4 to 7 of Port D 
    ;   - copy code from 'Initialize System' portion of main from Lab 2, be sure
    ;      that friendly prgramming practice is used (only affect upper 4 pins)
    
    return                  ; void return

global _writeLED      ; extern of writeLED() function goes in the C source file
_writeLED:
    ; TODO  implement function to set upper 4-bit value of Port D output based
    ;           on lower 4 bits of input operand
    ;   - for a function with only a single-byte operand, value is placed in W
    ; See Chapter 19. I/O Ports of data sheet

    return                  ; void return
