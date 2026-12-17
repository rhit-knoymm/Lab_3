#include <xc.inc>

; When assembly code is placed in a psect, it can be manipulated as a
; whole by the linker and placed in memory.  
;
; In this example, barfunc is the program section (psect) name, 'local' means
; that the section will not be combined with other sections even if they have
; the same name.  class=CODE means the barfunc must go in the CODE container.
; PIC18 should have a delta (addressible unit size) of 1 (default) since they
; are byte addressible.  PIC10/12/16 have a delta of 2 since they are word
; addressible.  PIC18 should have a reloc (alignment) flag of 2 for any
; psect which contains executable code.  PIC10/12/16 can use the default
; reloc value of 1.  Use one of the psects below for the device you use:

; psect   barfunc,local,class=CODE,delta=2 ; PIC10/12/16
psect   swfunc,local,class=CODE,reloc=2 ; PIC18

;global _bar ; extern of bar function goes in the C source file
;_bar:
;    movf PORTA,w    ; here we use a symbol defined via xc.inc
;    return
 global _swInit ; extern of swInit() function goes in the C source file
_swInit:   
    movlw 0x0F
    banksel TRISB
    iorwf TRISB, f, b
    
    movlw 0x00
    banksel ANSELB
    andwf ANSELB, f, b
    
    movlw 0x0F
    banksel WPUB
    iorwf WPUB, f, b


; TODO create switch init function for pins 0 to 3 of Port B
global _readSW ; extern of swInit() function goes in the C source file
_readSW:
    banksel PORTB
    COMF PORTB, w, b

    swapf WREG, w
 return
