.syntax unified
.thumb
.cpu cortex-m4

.global Reset_Handler

.section .text.Reset_Handler, "ax", %progbits
.type Reset_Handler, %function
.thumb_func
Reset_Handler:
        bl main

        hang:
                b hang

.section .text.Default_Handler, "ax", %progbits
.type Default_Handler, %function
.thumb_func
Default_Handler:
        b Default_Handler

.section .vector_table, "a", %progbits
.word stack
.word Reset_Handler
.rept 5
.word Default_Handler
.endr

.rept 4
.word 0
.endr

.rept 2
.word Default_Handler
.endr

.word 0

.rept 21
.word Default_Handler
.endr

.rept 4
.word 0
.endr

.rept 16
.word Default_Handler
.endr

.word 0

.rept 3
.word Default_Handler
.endr

.rept 4
.word 0
.endr

.word Default_Handler
.word 0

.rept 3
.word Default_Handler
.endr

.rept 4
.word 0
.endr

.rept 5
.word Default_Handler
.endr

.rept 6
.word 0
.endr

.rept 7
.word Default_Handler
.endr

.rept 7
.word 0
.endr

.word Default_Handler
.word 0
.word 0

.rept 2
.word Default_Handler
.endr
