#ifndef _SYSCALLS_H
#define _SYSCALLS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>  // For size_t

// Prototype for sbrk function
void *sbrk(size_t incr);

#ifdef __cplusplus
}
#endif

#endif  // _SYSCALLS_H
