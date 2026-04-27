# malloc

A few single-threaded allocator implementations.

- [x] arena
- [ ] stack
- [ ] pool
- [ ] free list
- [ ] buddy
- [ ] slab

## mmap and others

- mmap/munmap: creates a contiguous virtual address space.
- mprotect: change memory permissions (READ/WRITE/EXEC)
- msync: write changes of mmap'd file to disk. (not guaranteed with munmap)
- madvise:
- mlock, mlockall, munlock, munlockall
- mincore
- mremap
- remap_file_pages

## useful links

- [Managing free space](https://pages.cs.wisc.edu/~remzi/OSTEP/vm-freespace.pdf)
- [gingerBill's memory allocation strategies](https://www.gingerbill.org/series/memory-allocation-strategies/)
- [Allocators in different languages](https://antonz.org/allocators/)
- [Bonwick's slab allocator](https://people.eecs.berkeley.edu/~kubitron/courses/cs194-24-S14/hand-outs/bonwick_slab.pdf)
- [malloc tutorial](https://danluu.com/malloc-tutorial/)
- [You don't need free lists!](https://jakubtomsu.github.io/posts/bit_pools/)
- [Linux kernel virtual memory](https://en.wikibooks.org/wiki/The_Linux_Kernel/Memory#Virtual_memory)
- [Linux kernel docs page tables](https://docs.kernel.org/mm/page_tables.html)
- [Process address space (linux)](https://www.kernel.org/doc/gorman/html/understand/understand007.html)
