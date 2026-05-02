/*
 * Main header file for the sandpile exercise
 */

#ifndef SANDPILE_H
#define SANDPILE_H

/*
 * System size L
 * We keep L fixed at 512 for standard runs, but you can change this
 * to 1024 or larger for your final scaling tests if needed.
 */
#define L 512

/*
 * A couple of constants
 */
#define MAXH 3
#define NRGB 3

/*
 * Prototypes for supplied functions
 */

/*
 * Visualisation
 * Note: We only need the dynamic version for our 2D code
 */
void sandwritedynamic(char *cellfile, int **cell, int l);

#endif

