# Port status

Updated: 2026-12-11

| Area | Status | Evidence / limitation |
|---|---|---|
| Dedicated i686 Legacy BIOS branch | Done | port/i686-legacy-bios |
| Stage 0 boot probe | Passed | Earlier Actions run #2 |
| Stage 1 GDT / IDT / exceptions | Implemented; CI pending | Vectors 0-47 |
| Physical frame bitmap | Implemented; CI pending | Multiboot2 map, capped at 4 GiB |
| PIT timer | Implemented; CI pending | 100 Hz IRQ0 |
| PS/2 keyboard | Implemented; CI pending | Basic set-1 make codes |
| Original LowOS kernel port | Blocked | Authorized source required |
| LowFS / desktop / apps / drivers | Not started | Requires source and ABI work |
| Real hardware testing | Not started | Requires physical test hardware |

Stage 1 is not passed until Actions builds, boots QEMU and observes GDT, IDT, PMM, PIT and READY markers. PMM is preliminary and must reserve all modules/firmware regions and receive allocator tests before paging or general allocation.
