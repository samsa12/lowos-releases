.section .multiboot2,"a"
.balign 8
mb2_header:
    .long 0xe85250d6
    .long 0
    .long mb2_header_end - mb2_header
    .long -(0xe85250d6 + (mb2_header_end - mb2_header))
    .short 0
    .short 0
    .long 8
mb2_header_end:

.section .text
.code32
.global _start
.type _start, @function
.extern kernel_main
_start:
    cli
    mov $stack_top, %esp
    xor %ebp, %ebp
    push %ebx
    push %eax
    call kernel_main
.hang:
    cli
    hlt
    jmp .hang
.size _start, . - _start

.section .bss
.balign 16
stack_bottom:
    .skip 16384
stack_top:
.section .note.GNU-stack,"",@progbits
