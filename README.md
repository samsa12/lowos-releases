# LowOS™

**A new operating system, written from scratch, that is built to run on the weakest hardware, so old computers don't get thrown away.**

I'm one student, building it in my spare time. It has its own kernel, desktop and apps. It's an early alpha: it works, but it has bugs.

- Website: https://lowos-h0ec.netlify.app
- Download: [Releases](../../releases) (free)
- Contact: LowOS2026@proton.me

![The LowOS desktop](images/desktop.jpg)

## Why it exists
Plenty of old laptops still work but feel too slow for modern systems, and get thrown away. LowOS is made to feel quick on a modest laptop, the kind with 2 GB of memory. My own test machine is an old HP Stream with 2 GB, and it's also my development machine.

## Where it stands (the honest version)
| | |
|---|---|
| **Tested in a virtual machine (QEMU)** | Yes. The website's 1.2 s boot and 106 MB memory numbers were measured there. |
| **Tested on real hardware** | **One laptop only:** HP Stream x360 11-aa, Intel Celeron N3060, 2 GB RAM, 32 GB storage. |
| **Works on that laptop** | Screen, touchpad, keyboard and shortcuts, sound, Freedoom, ClassiCube. The Intel graphics driver starts and the chip answers. |
| **Doesn't work yet there** | USB sticks plugged in while it runs, the SD card slot, Wi-Fi, the touch screen. |
| **Everything else** | Untested. It may not boot on your computer. |

Don't put it on a computer with data you can't lose.

## What's in it
- **Its own 64-bit kernel:** several cores, processes and threads. Programs talk through handles and ports, and a program can only use what it was handed.
- **LowFS, its own file system:** checksums on every block, saves that can't be left half-done by a power cut, snapshots, and fewer writes to the drive.
- **A desktop:** taskbar, Start menu, Files, Task Manager, Terminal, Settings, Calendar, Clock, Notes, Calculator, Text Editor, Image Viewer.
- **Safety:** sign-in and accounts, app permissions, a firewall, and virus and ransomware protection.
- **Networking:** TCP/IP, DHCP, DNS and HTTPS.
- **Compatibility layers:** runs Linux programs unchanged (Python, Node.js, Go and a MongoDB server run on it) and Windows programs (including 3D through OpenGL).
- **Graphics:** its own software OpenGL 1.x library; modern OpenGL through Mesa; accelerated OpenGL in QEMU through the host's GPU. An Intel graphics driver (Haswell and Braswell) is written. Vulkan and DirectX are not done.
- About 74,000 lines of its own code, not counting tests or outside libraries.

| | |
|---|---|
| ![Start menu](images/start-menu.jpg) | ![Files](images/files.jpg) |
| ![Task Manager](images/taskmgr.jpg) | ![Terminal](images/terminal-window.jpg) |

*Screenshots are LowOS running in the QEMU virtual machine.*

## Try it
**In a virtual machine (the safe way):**
1. Download `lowos-alpha-0.1.0.iso` from [Releases](../../releases). Optional: check the SHA-256 shown there.
2. Install QEMU (free, qemu.org). Give it at least 2 GB of memory.
3. Run:
   ```
   qemu-system-x86_64 -M q35 -m 2G -cdrom lowos-alpha-0.1.0.iso -no-reboot
   ```
   On Windows it's faster with `-accel whpx,kernel-irqchip=off` added.

**From a USB stick (real hardware):** write the same file to a stick with Rufus in "DD Image" mode, then boot from it. It runs from the stick and does not touch your computer's disk unless you run its Installer app. I've tested this on one laptop only.

## Known issues
- All other hardware is untested.
- No Wi-Fi yet, so wired network cards only.
- Graphics acceleration is not finished. 3D programs can be slow.
- The Linux and Windows layers run many programs, not all.
- Full list: https://lowos-h0ec.netlify.app/#issues

## Roadmap
Next: Wi-Fi and more network and sound chips, more real-hardware testing, graphics acceleration on real GPUs, and a Flash player. More in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Source code
The source is private for now. **I plan to make it public at 5,000 downloads** (the goals are on the website). Outside code that LowOS includes keeps its own licence: see [THIRD-PARTY.md](THIRD-PARTY.md). The GPL-licensed Doom engine source is attached to the [release](../../releases).

## Report a bug / help
[Open an issue](../../issues/new/choose) and tell me your computer model, how you ran LowOS (virtual machine or USB), and what you did before it broke. Wi-Fi and network cards, and other laptops to test on, are the most useful things anyone could give me.

LowOS isn't affiliated with any other operating system or company.
