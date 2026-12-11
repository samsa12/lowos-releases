#include <stdint.h>
#define VGA_MEMORY ((volatile uint16_t *)0xB8000)
#define VGA_ATTR 0x0F
#define COM1 0x3F8

static inline void outb(uint16_t port, uint8_t value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
static void serial_init(void) {
    outb(COM1 + 1, 0x00); outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03); outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03); outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x0B);
}
static void serial_putc(char c) {
    unsigned int spin = 1000000;
    while ((inb(COM1 + 5) & 0x20) == 0 && --spin) { }
    outb(COM1, (uint8_t)c);
}
static void serial_write(const char *s) {
    while (*s) { if (*s == '\n') serial_putc('\r'); serial_putc(*s++); }
}
static void vga_write(const char *s) {
    volatile uint16_t *vga = VGA_MEMORY;
    unsigned int i = 0;
    while (s[i] && i < 80) {
        vga[i] = (uint16_t)((VGA_ATTR << 8) | (uint8_t)s[i]);
        ++i;
    }
}
void kernel_main(uint32_t multiboot_magic, uint32_t multiboot_info) {
    (void)multiboot_info;
    serial_init();
    if (multiboot_magic != 0x36d76289) {
        serial_write("ERROR: invalid Multiboot2 boot magic\n");
        vga_write("LowOS i686 Stage 0: invalid boot magic");
        return;
    }
    vga_write("LowOS i686 Legacy BIOS - Stage 0 boot probe");
    serial_write("LOWOS-I686-STAGE0: BOOT OK\n");
    serial_write("Architecture: 32-bit x86 protected mode (i686 baseline)\n");
    serial_write("Boot protocol: Multiboot2 via GRUB PC BIOS\n");
    serial_write("Diagnostic scaffold only; not the LowOS kernel.\n");
    for (;;) { __asm__ volatile ("cli; hlt"); }
}
