// SPDX-License-Identifier: BSD-2-Clause-Patent
#ifndef DARWINBOOT_WINDOW_SIZE_H
#define DARWINBOOT_WINDOW_SIZE_H
// Allocation still requires one real conventional-memory run. This is a
// parser bound, never a declaration of available RAM.
static inline int DarwinWindowSizeValid(unsigned long long size) {
  return size >= 0x10000000ULL && size <= 0x400000000ULL && !(size & 0x1fffffULL);
}
// A request above this may shrink to the largest run when no run holds it
// whole (the kernel's offset in its 2 MiB block, UEFI's own pages at the top
// of DRAM), never below it: the window every board ran with before.
#define DARWIN_WINDOW_FLOOR 0x200000000ULL
// The window to take from a run with Avail bytes after its aligned start:
// the request if it fits, else (requests above the floor only) the run's
// whole 2 MiB blocks when they reach the floor, else 0.
static inline unsigned long long DarwinWindowFit(unsigned long long request, unsigned long long avail) {
  unsigned long long fit = avail & ~0x1fffffULL;
  if (avail >= request) { return request; }
  if (request <= DARWIN_WINDOW_FLOOR || fit < DARWIN_WINDOW_FLOOR) { return 0; }
  return fit;
}
#endif
