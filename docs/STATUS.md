# Port status

Updated: 2026-12-11

| Area | Status | Evidence / limitation |
|---|---|---|
| Fork of public LowOS releases repository | Done | Upstream release files retained |
| Dedicated i686 Legacy BIOS branch | Done | port/i686-legacy-bios |
| 32-bit diagnostic kernel source | Added | Stage 0 only |
| ELF32 / EM_386 validation | Passed | GitHub Actions run #2 |
| Multiboot2 header validation | Passed | grub-file accepted kernel |
| Legacy BIOS ISO | Passed | ISO created successfully |
| QEMU boot test | Passed | QEMU serial marker observed |
| Original LowOS kernel port | Blocked | Upstream source is private |
| LowFS / desktop / apps / drivers | Not started | Requires source, ABI and architecture work |
| Real hardware testing | Not started | Requires compatible test hardware |

## CI evidence

GitHub Actions run #2 completed successfully on 2026-12-11. It compiled the ELF32/EM_386 kernel, validated the Multiboot2 header, created the Legacy BIOS ISO, booted it in QEMU, and observed the serial marker `LOWOS-I686-STAGE0: BOOT OK`. The workflow artifact is named `lowos-i686-legacy-stage0`. This validates Stage 0 in QEMU only, not on physical hardware.

Do not change a pending item to passed until the corresponding workflow evidence exists.
