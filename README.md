# shimanauskOS

A public-domain hobby operating system.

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

Physical memory management using a frame stack.

As the frame stack shrinks, virtual memory required by it gets unmapped (and
pushed back to the frame stack). This way, when the operating system uses a lot
of memory, the frame stack requires very little.
