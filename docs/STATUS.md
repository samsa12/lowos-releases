# Port status

Updated: 2026-12-11

| Area | Status | Evidence / limitation |
|---|---|---|
| Fork of public LowOS releases repository | Done | Upstream release files retained |
| Dedicated i686 Legacy BIOS branch | Done | port/i686-legacy-bios |
| 32-bit diagnostic kernel source | Added | Stage 0 only |
| ELF32 / EM_386 validation | CI pending | Workflow must run |
| Multiboot2 header validation | CI pending | grub-file check |
| Legacy BIOS ISO | CI pending | GRUB PC + xorriso |
| QEMU boot test | CI pending | Serial marker required |
| Original LowOS kernel port | Blocked | Upstream source is private |
| LowFS / desktop / apps / drivers | Not started | Requires source, ABI and architecture work |
| Real hardware testing | Not started | Requires compatible test hardware |

Do not change a pending item to passed until the corresponding workflow evidence exists.
