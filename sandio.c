#include <stdio.h>
#include <stdlib.h>
#include "sandpile-2d.h"

// Function to write the sandpile in RGB colour Portable Pixmap (PPM) format.

void sandwrite(char *sandfile, int height[L][L])
{
FILE *fp;
int i, j, npix, c;
static int pixperline = 12;

// Encoding is black, green, magenta, yellow
int col[MAXH+1][NRGB] = { {0,0,0}, {0,1,0}, {1,0,1}, {1,1,0} };

// Write the file

printf("sandwrite: opening file <%s>\n", sandfile);
fp = fopen(sandfile, "w");
printf("sandwrite: writing data in file\n");

// Start with the PPM header
fprintf(fp, "P3\n");
fprintf(fp, "# Written by sandwrite\n");
fprintf(fp, "%d %d\n", L, L) ;
fprintf(fp, "%d\n", 1) ;

npix = 0;

for (j=L-1; j >= 0; j--)
    {
        for (i=0; i < L; i++)
        {
            npix++;
            c = height[i][j];
            if (c > MAXH) c = MAXH;

            // Making sure lines wrap after pixperline pixels
            if (npix == 1)
            {
                fprintf(fp, "%1d %1d %1d", col[c][0], col[c][1], col[c][2]);
            }
            else if (npix%pixperline == 0)
            {
                fprintf(fp, "\n%1d %1d %1d", col[c][0], col[c][1], col[c][2]);
            }
            else
            {
                fprintf(fp, " %1d %1d %1d", col[c][0], col[c][1], col[c][2]);
            }
        }
    }

if (npix%pixperline != 0) fprintf(fp, "\n");

printf("sandwrite completed\n");

fclose(fp);

}

// Dynamic version of sandwrite for use with dynamically allocated arrays

void sandwritedynamic(char *sandfile, int **height, int grid_size)
{
FILE *fp;
int i, j, npix, c;
static int pixperline = 12;

// Encoding is black, green, magenta, yellow
int col[MAXH+1][NRGB] = { {0,0,0}, {0,1,0}, {1,0,1}, {1,1,0} };

// Write the file

printf("sandwritedynamic: opening file <%s>\n", sandfile);
fp = fopen(sandfile, "w");
printf("sandwritedynamic: writing data in file\n");

// Start with the PPM header

fprintf(fp, "P3\n");
fprintf(fp, "# Written by sandwrite\n");
fprintf(fp, "%d %d\n", grid_size, grid_size) ;
fprintf(fp, "%d\n", 1) ;

npix = 0;

for (j=grid_size-1; j >= 0; j--)
    {
        for (i=0; i < grid_size; i++)
        {
            npix++;
            c = height[i][j];
            if (c > MAXH) c = MAXH;

            if (npix == 1)
            {
                fprintf(fp, "%1d %1d %1d", col[c][0], col[c][1], col[c][2]);
            }
            else if (npix%pixperline == 0)
            {
                fprintf(fp, "\n%1d %1d %1d", col[c][0], col[c][1], col[c][2]);
            }
            else
            {
                fprintf(fp, " %1d %1d %1d", col[c][0], col[c][1], col[c][2]);
            }
        }
    }

if (npix%pixperline != 0) fprintf(fp, "\n");

printf("sandwritedynamic completed\n");

fclose(fp);

}
