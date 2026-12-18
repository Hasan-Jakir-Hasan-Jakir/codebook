/* Description: When you need to dynamically allocate many objects and don't care about freeing them.
 * "new X" otherwise has an overhead of something like 0.05us + 16 bytes per allocation.
 * Status: tested */
// Either globally or in a single class:
#include <cassert>
#include <cstddef>
alignas(max_align_t) static char buf[450<<20];
void * operator new(size_t s) {
  static size_t i = sizeof buf;
  assert(s <= i);
  return &buf[i = (i - s) & ~15];
}
void operator delete(void *) noexcept {}
void operator delete(void *, size_t) noexcept {}
