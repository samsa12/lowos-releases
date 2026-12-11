BUILD := build
CC := gcc
AS := gcc
LD := ld
CFLAGS := -m32 -march=i686 -mtune=generic -std=gnu11 -O2 -ffreestanding -fno-pie -fno-pic -fno-stack-protector -fno-asynchronous-unwind-tables -fno-unwind-tables -mno-mmx -mno-sse -mno-sse2 -msoft-float -Wall -Wextra -Werror
ASFLAGS := -m32 -march=i686 -ffreestanding -fno-pie -fno-pic
LDFLAGS := -m elf_i386 -T linker.ld -nostdlib
.PHONY: all clean verify iso
all: $(BUILD)/kernel.elf
$(BUILD):
	mkdir -p $(BUILD)
$(BUILD)/boot.o: src/boot.S | $(BUILD)
	$(AS) $(ASFLAGS) -c $< -o $@
$(BUILD)/stage1.o: src/stage1.S | $(BUILD)
	$(AS) $(ASFLAGS) -c $< -o $@
$(BUILD)/stage1-c.o: src/stage1.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@
$(BUILD)/kernel.elf: $(BUILD)/boot.o $(BUILD)/stage1.o $(BUILD)/stage1-c.o linker.ld
	$(LD) $(LDFLAGS) -o $@ $(BUILD)/boot.o $(BUILD)/stage1.o $(BUILD)/stage1-c.o
verify: $(BUILD)/kernel.elf
	readelf -h $< | grep -q 'Class:.*ELF32'
	readelf -h $< | grep -q 'Machine:.*Intel 80386'
	grub-file --is-x86-multiboot2 $<
	@echo "PASS: ELF32 / EM_386 / Multiboot2"
iso: $(BUILD)/kernel.elf
	mkdir -p $(BUILD)/iso/boot/grub
	cp $(BUILD)/kernel.elf $(BUILD)/iso/boot/kernel.elf
	cp boot/grub.cfg $(BUILD)/iso/boot/grub/grub.cfg
	grub-mkrescue -o $(BUILD)/lowos-i686-stage1.iso $(BUILD)/iso
clean:
	rm -rf $(BUILD)
