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
    movlw   0x0F   ; load W with bitmask to clear upper 4 bits
    banksel LATD            ; set Bank Select value for LATx registers (bank 01)
    andwf   LATD, f, b      ; bitwise-AND W with LATD and store result in LATD
    
    movlw 0x0F ; setting up the top 4 bits to be output
    banksel TRISD
    andwf TRISD, f, b
    
    movlw 0x0F ; setting up the top 4 bits to be push-pull
    banksel ODCOND
    andwf ODCOND, f, b
    
    return                  ; void return

global _writeLED(); extern of writeLED() function goes in the C source file
_writeLED:
    banksel PORTD
    movwf PORTD
    swapf PORTD
    
    return                   ; void return
