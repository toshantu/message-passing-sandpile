
#ifndef ARRAYMALLOC_H
#define ARRAYMALLOC_H

#include <stddef.h>

void **arraymalloc2d(int nx, int ny, size_t typesize);
void ***arraymalloc3d(int nx, int ny, int nz, size_t typesize);

#endif
