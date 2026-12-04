# How LowOS is put together (short version)

Everything below is written for LowOS unless marked as outside code in [THIRD-PARTY.md](../THIRD-PARTY.md).

**Kernel.** A 64-bit kernel with several cores, processes, threads and a scheduler. Programs start with `spawn` (there is no `fork`).

**Handles and ports.** Every file, window, process and port is a handle with rights. A program can only use what it has been handed. Programs talk by sending messages through ports, and a message can carry handles, so one program can give another a single file and nothing more. Shared memory and pipes sit alongside. This is the same family of ideas as Mach and Fuchsia.

**LowFS.** The file system uses copy-on-write with two alternating checkpoints, so a crash leaves either the old or the new version of a file. Every block has a checksum. Small edits rewrite a small block, and temporary files stay in memory, so there are fewer writes to flash drives. It also tells SSDs which blocks are free (TRIM) and reads the drive's health report.

**Desktop and window system.** A window manager runs as its own program. The toolkit gives every app keyboard use and text size and high-contrast settings. Each app lives in its own folder.

**Drivers.** Disks (SATA, NVMe, SD and eMMC, USB storage), USB keyboards and mice, network cards (several), Intel HD Audio, and graphics: a virtual GPU (virtio-gpu) and an Intel graphics driver for Haswell and Braswell. Most of these have been tested only in QEMU; see the status table in the README.

**Compatibility layers.** A Linux layer runs unmodified Linux programs. A Windows layer runs 64-bit and 32-bit Windows programs, with windows, 2D, OpenGL and sound.

**Graphics.** LowOS has its own software OpenGL 1.x library. Modern OpenGL comes from Mesa, an outside open-source library. Vulkan and DirectX are planned, not done.

**Security.** Sign-in, app permissions, a firewall, a virus scanner, ransomware protection, and signed system files. None of this has been independently reviewed.
