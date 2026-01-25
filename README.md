# shimanauskOS

A public-domain hobby operating system.

## Design (x86-64)

Higher-half kernel.

### Memory management

Using 4KiB pages only.

The first 1MiB is identity mapped.

Physical memory management using a frame stack.

As the frame stack shrinks, virtual memory required by it gets unmapped (and
pushed back to the frame stack). This way, when the operating system uses a lot
of memory, the frame stack requires very little.
