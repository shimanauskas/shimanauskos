# shimanauskOS

A public-domain hobby operating system.

## Design (x86-64)

Higher-half kernel.

### Memory management

Using 4KiB pages only.

The first 1MiB is identity mapped.

Physical memory management using a frame stack.

As frame stack shrinks, virtual memory required by it gets unmapped (and pushed
back to it). This way, when the operating system uses a lot of memory, frame
stack requires very little.
