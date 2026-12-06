# shimanauskOS

A public-domain hobby operating system for BIOS-based x86-64 PCs.

It is intended to be able to be ported.

## How to run

If you're on a Debian-based x86-64 Linux distribution, first install
`binutils`, `gcc`, `make`, and `qemu-system-x86` using these commands:

	sudo apt update
	sudo apt install binutils gcc make qemu-system-x86

Navigate to `shimanauskos` directory, then, to build, issue:

	make

Or, you can build and run in one go using:

	make run

## Design (x86-64)

Higher-half kernel.

### Memory management

Using 4KiB pages only.

The first 1MiB is identity mapped.

Physical memory management uses a frame stack. As the frames are being freed,
they are used to map more memory for the stack. As the frames are being
allocated, memory no longer required by the stack gets unmapped and handed out.
This way, when the operating system uses a lot of memory, the frame stack
requires very little.
