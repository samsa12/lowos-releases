# Stage 1 hardware foundations

This is an experimental i686 Multiboot2 kernel scaffold, not the proprietary LowOS kernel.

Implemented: flat ring-0 GDT; IDT vectors 0-47; assembly exception and IRQ stubs; 8259 PIC remap; Multiboot2 memory-map parser; physical-frame bitmap capped at 4 GiB; PIT at 100 Hz; basic PS/2 set-1 key make-code output over COM1.

Limitations: no ring 3, TSS, paging, virtual memory, SMP, APIC, USB HID, keyboard modifiers/layout, heap, exception recovery or register dump. PMM reserves the first 2 MiB and Multiboot info but not all modules/firmware ranges. Allocator tests and physical hardware testing remain outstanding. No proprietary LowOS source is included.
