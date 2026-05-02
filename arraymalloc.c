
#include <stdio.h>
#include <stdlib.h>
#include "arraymalloc.h"

void **arraymalloc2d(int nx, int ny, size_t typesize)
{
size_t it, nxt, nyt, mallocsize;
void **array2d;

nxt = nx;
nyt = ny;

// Total memory requirements including pointers
mallocsize = nxt*sizeof(void *) + nxt*nyt*typesize;

array2d = (void **) malloc(mallocsize);

// Set first pointer to first element of data
array2d[0] = (void *) (array2d + nxt);

for(it=1; it < nxt; it++)
    {
        array2d[it] = (void *) (((char *) array2d[it-1]) + nyt*typesize);
    }

return array2d;

}

void ***arraymalloc3d(int nx, int ny, int nz, size_t typesize)
{
void ***array3d;
size_t it, jt, nxt, nyt, nzt, mallocsize;

nxt = nx;
nyt = ny;
nzt = nz;

// Total memory requirements including pointers
mallocsize = (nxt + nxt*nyt)*sizeof(void *) + nxt*nyt*nzt*typesize;

array3d = (void ***) malloc(mallocsize);

for (it=0; it < nxt; it++)
    {
        array3d[it] = (void **) (array3d + nxt + nyt*it);

        for (jt=0; jt < nyt; jt++)
        {
            array3d[it][jt] = (void *) (array3d + nxt + nxt*nyt) +
                              nzt*typesize*(nyt*it + jt);
        }
    }

return array3d;

}
