.section .text
.code32
.global gdt_flush
gdt_flush:
 mov 4(%esp),%eax
 lgdt (%eax)
 mov $0x10,%ax
 mov %ax,%ds
 mov %ax,%es
 mov %ax,%fs
 mov %ax,%gs
 mov %ax,%ss
 ljmp $0x08,$1f
1: ret
.global idt_load
idt_load:
 mov 4(%esp),%eax
 lidt (%eax)
 ret
.extern interrupt_dispatch
.macro N n
.global isr\n
isr\n:
 pushl $0
 pushl $\n
 jmp common
.endm
.macro E n
.global isr\n
isr\n:
 pushl $\n
 jmp common
.endm
N 0
N 1
N 2
N 3
N 4
N 5
N 6
N 7
E 8
N 9
E 10
E 11
E 12
E 13
E 14
N 15
N 16
E 17
N 18
N 19
N 20
E 21
N 22
N 23
N 24
N 25
N 26
N 27
N 28
E 29
E 30
N 31
N 32
N 33
N 34
N 35
N 36
N 37
N 38
N 39
N 40
N 41
N 42
N 43
N 44
N 45
N 46
N 47
common:
 pushal
 push %ds
 push %es
 push %fs
 push %gs
 mov $0x10,%ax
 mov %ax,%ds
 mov %ax,%es
 mov %ax,%fs
 mov %ax,%gs
 mov %esp,%eax
 pushl 48(%eax)
 call interrupt_dispatch
 add $4,%esp
 pop %gs
 pop %fs
 pop %es
 pop %ds
 popal
 add $8,%esp
 iret
.global isr_stub_table
isr_stub_table:
.long isr0
.long isr1
.long isr2
.long isr3
.long isr4
.long isr5
.long isr6
.long isr7
.long isr8
.long isr9
.long isr10
.long isr11
.long isr12
.long isr13
.long isr14
.long isr15
.long isr16
.long isr17
.long isr18
.long isr19
.long isr20
.long isr21
.long isr22
.long isr23
.long isr24
.long isr25
.long isr26
.long isr27
.long isr28
.long isr29
.long isr30
.long isr31
.long isr32
.long isr33
.long isr34
.long isr35
.long isr36
.long isr37
.long isr38
.long isr39
.long isr40
.long isr41
.long isr42
.long isr43
.long isr44
.long isr45
.long isr46
.long isr47
.section .note.GNU-stack,"",@progbits
