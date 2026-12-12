    .section .vectors
    .word 0x20001000
    .word _reset
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .word Vectir_handler
    .section .text
.thumb_func
_reset:
    bl main
    b .
.thumb_func
Vectir_handler:
    b .  
    
