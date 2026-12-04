/**
 * Copyright (c) 2025 Rose-Hulman Institute of Technology. All Rights Reserved.
 *
 * Implementation of the memory area with several types.
 *
 * @author Mateo Fernandez-Tyson
 * @date   12/3/2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mem.h"

// The length of the header we are using.
#define HLEN 2 * sizeof(int)

/**
 * Implementation of getmem()
 */
void *
getmem(int nc, int ni)
{
  size_t size = nc * sizeof(char) + ni * sizeof(int);
  // Size to nearest multiple of 4
  if (size % 4 != 0)
    size += 4 - size % 4;
  
  // Allocate area
  void* p = malloc(size + HLEN); // Add 2 bytes for hidden header

  // Populate header with nc and ni
  *(int*)p = nc;
  *((int*)p + 1) = ni;

  // Give only the data portion
  return p + 8;
}

/**
 * Implementation of freemem()
 */
void
freemem(void *mem)
{
  free(mem - 8);
}

/**
 * Implementation of getnc()
 */
int
getnc(void *mem)
{
  return *((int*)mem - 2);
}

/**
 * Implementation of getni()
 */
int
getni(void *mem)
{
  return *((int*)mem - 1);
}

/**
 * Implementation of getstr()
 */
char *
getstr(void *mem)
{
  return (char*)mem; // First section after 8-byte header
}

/**
 * Implementation of getintptr()
 */
int *
getintptr(void *mem)
{
  int nc = *((int*)mem - 2);
  int ni = *((int*)mem - 1);
  
  if (ni == 0) return 0;
  else {
    return (int*)mem + nc;
  }
}

/**
 * Implementation of getint_at()
 */
int
getint_at(void *mem, int idx, int *res)
{
  int ni = *((int*)mem - 1);

  if (idx < 0 || idx >= ni) return -1;
  
  int* int_mem = getintptr(mem);
  *res = *(int_mem + idx);

  return 0;
}

/**
 * Implementation of setint_at()
 */
int
setint_at(void *mem, int idx, int val)
{
  int ni = *((int*)mem - 1);

  if (idx < 0 || idx >= ni) return -1;
  
  int* int_mem = getintptr(mem);
  *(int_mem + idx) = val;

  return 0;
}

/**
 * Implementation of cpstr()
 */
size_t
cpstr(void *mem, const char *str, size_t len)
{
  int nc = *((int*)mem - 2);
  
  if (len >= nc) {
    memcpy(mem, str, nc - 1);
    memcpy(mem + nc - 1, "", 1);
    return nc;
  }
  else {
    memcpy(mem, str, len);
    memcpy(mem + len, "", 1);
    return len + 1;
  }
}
