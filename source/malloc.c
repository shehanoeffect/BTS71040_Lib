#include "malloc.h"
#include <errno.h>  // Ensure errno and ENOMEM are included
#include <stdint.h> // Ensure uint8_t is defined

void *sbrk(size_t incr)
{
  extern uint8_t __heap_base__;
  extern uint8_t __heap_end__;
  static uint8_t *p = &__heap_base__;
  static uint8_t *newp;

  newp = p + incr;
  if (newp > &__heap_end__)
  {
    errno = ENOMEM;
    return (void *)-1;
  }
  p = newp;
  return p;
}
