# Unofficial LowOS i686 Legacy Port — plan

## Scope and honesty

This branch is an independent community porting workspace based on the public LowOS release repository. The upstream README states that the original kernel, desktop and applications source is private. Nothing in this branch is the original LowOS kernel, and no original source has been reverse-engineered or copied.

The first deliverable is only a tiny diagnostic kernel proving that a 32-bit ELF can be built and booted through GRUB Multiboot2 in a Legacy BIOS virtual machine. It is not a usable operating system and does not contain LowFS, the LowOS desktop, drivers, compatibility layers, security stack, or installer.

Respect upstream ownership, trademarks, release terms, and third-party licences. Keep this work clearly labelled unofficial. Do not redistribute upstream binaries or assets unless their licence permits it.

## Target profile

- CPU mode: 32-bit x86 protected mode.
- Initial compiler baseline: i686, conservative no-MMX/no-SSE/no-SSE2 flags.
- Boot: Legacy PC BIOS / CSM with GRUB PC (i386-pc) and Multiboot2.
- Test machine: QEMU qemu-system-i386, generic PC machine.
- Later hardware candidates: Intel Atom N270/N280 and Core 2 Duo, after capability detection and real-hardware validation.

This profile does not promise support for every 386/486-class processor. The i686 baseline is intentionally more recent than the oldest x86 chips.

## Milestones

1. **Stage 0 — boot probe (current):** ELF32/EM_386, Multiboot2 header, VGA text and serial output, cloud build, QEMU BIOS smoke test.
2. **Stage 1 — kernel foundations:** GDT/IDT, exception reporting, PIC/APIC strategy, PIT/HPET timer, keyboard controller, physical memory map and allocator.
3. **Stage 2 — memory and execution:** paging without assuming PAE, virtual memory, ELF32 loader, process/thread model and syscall ABI.
4. **Stage 3 — devices and storage:** PCI enumeration, block-device abstraction, ATA/AHCI where suitable, USB input/storage, framebuffer and audio/network foundations.
5. **Stage 4 — LowOS architecture mapping:** obtain authorised upstream source; map handles/ports, scheduler, LowFS, services and graphics architecture to IA-32 constraints.
6. **Stage 5 — userland and desktop:** rebuild compatible libraries and applications as 32-bit; port services and desktop only when source and licences permit.
7. **Stage 6 — security and release:** signing/trust model, installer/recovery, reproducible builds, hardware matrix and release documentation.

## Non-goals for Stage 0

- No claim of LowOS feature parity.
- No binary header patching or relabelling x86-64 code as i386.
- No assumption that 64-bit executables, libraries or drivers can run in 32-bit mode.
- No PAE, SSE, SSE2, UEFI IA32, or long mode dependency in the initial boot probe.

## Build and test

The workflow at .github/workflows/i686-legacy.yml installs the toolchain, builds the kernel, checks ELF class/machine and Multiboot2 recognition, creates a GRUB BIOS ISO, and boots it in QEMU. The serial log must contain LOWOS-I686-STAGE0: BOOT OK.

A successful Stage 0 workflow proves only that this diagnostic image boots in the CI virtual machine. It does not prove compatibility with physical laptops.
