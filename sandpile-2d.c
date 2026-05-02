#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include "sandpile-2d.h"
#include "arraymalloc.h"

// 2D Sandpile Parallel Program

void update_sandpile(int **oldh, int **newh, int lx, int ly, int *localnchange);
void halo_swap(int **oldh, int lx, int ly, MPI_Comm cart_comm, int north, int south, int east, int west, MPI_Datatype col_type);
void collect_results(int **oldh, int **height, int lx, int ly, int grid_size, int coords[2], int dims[2], MPI_Comm cart_comm);

int main(int argc, char *argv[])
{

// MPI variables
MPI_Comm cart_comm;
int size, rank;
int dims[2] = {0, 0};      // Process grid dimensions
int periods[2] = {0, 1};   // Non-periodic in i and periodic in j
int coords[2];             // Process coordinates in grid
int north, south, east, west;  // Neighbour ranks
MPI_Datatype col_type;  // Custom datatype for vertical halos

// Simulation variables
int **oldh, **newh;  // Arrays with halos
int **height;  // Global array for output (rank 0 only)
int lx, ly;  // Local array dimensions
int i, j, step, maxstep, printfreq;
int pileheight, offset, nchange, localnchange;
int global_offset_i, global_offset_j, local_offset_i, local_offset_j;
int sandpiles, local_sandpiles;

// Timing variables
double start_time, end_time, total_time, time_per_step;

// Initialize MPI
MPI_Init(&argc, &argv);
MPI_Comm_size(MPI_COMM_WORLD, &size);
MPI_Comm_rank(MPI_COMM_WORLD, &rank);

// Check command line arguments
if (argc != 2)
    {
        if (rank == 0)
        {
            printf("Usage: %s <offset>\n", argv[0]);
        }
        MPI_Finalize();
        return 1;
    }

offset = atoi(argv[1]);

// Create 2D Cartesian topology
MPI_Dims_create(size, 2, dims);
MPI_Cart_create(MPI_COMM_WORLD, 2, dims, periods, 0, &cart_comm);
MPI_Cart_coords(cart_comm, rank, 2, coords);

// Get neighbour ranks using Cart_shift
MPI_Cart_shift(cart_comm, 0, 1, &north, &south);
MPI_Cart_shift(cart_comm, 1, 1, &west, &east);

// Calculate local array dimensions
lx = L / dims[0];
ly = L / dims[1];

// Verify even decomposition
if (L % dims[0] != 0 || L % dims[1] != 0)
    {
        if (rank == 0)
        {
            printf("ERROR: L=%d must be divisible by dims[0]=%d and dims[1]=%d\n",
                   L, dims[0], dims[1]);
        }
        MPI_Finalize();
        return 1;
    }

if (rank == 0)
    {
        printf("sandpile-2d: running on %d processes\n", size);
        printf("sandpile-2d: process grid = %d x %d\n", dims[0], dims[1]);
        printf("sandpile-2d: local domain = %d x %d\n", lx, ly);
        printf("sandpile-2d: L = %d, offset = %d\n", L, offset);
    }

// Allocate arrays with halos
oldh = (int **) arraymalloc2d(lx+2, ly+2, sizeof(int));
newh = (int **) arraymalloc2d(lx+2, ly+2, sizeof(int));

// Allocate global array on rank 0 only

if (rank == 0)
    {
        height = (int **) arraymalloc2d(L, L, sizeof(int));
    }

// Create MPI datatype for vertical columns
    MPI_Type_vector(lx, 1, ly+2, MPI_INT, &col_type);
    MPI_Type_commit(&col_type);

// Initialize arrays to zero
for (i = 0; i <= lx+1; i++)
    {
        for (j = 0; j <= ly+1; j++)
        {
            oldh[i][j] = 0;
            newh[i][j] = 0;
        }
    }

// Set initial pile height
pileheight = 2 * L * L;
maxstep = 5 * pileheight / 4;

// Determine which process owns the initial pile
global_offset_i = offset;
global_offset_j = offset;

int owner_i = global_offset_i / lx;
int owner_j = global_offset_j / ly;

if (coords[0] == owner_i && coords[1] == owner_j)
    {
        local_offset_i = global_offset_i - coords[0] * lx;
        local_offset_j = global_offset_j - coords[1] * ly;

        // Adding 1 for halo
        oldh[local_offset_i + 1][local_offset_j + 1] = pileheight;
        printf("Rank %d at coords (%d,%d) owns initial pile at local (%d,%d)\n",
        rank, coords[0], coords[1], local_offset_i, local_offset_j);
    }

// Synchronize before starting timer
MPI_Barrier(cart_comm);
start_time = MPI_Wtime();

// Main simulation loop
printfreq = 5000;

for (step = 1; step <= maxstep; step++)
    {

        // Swap halos with neighbours using non-blocking communication
        halo_swap(oldh, lx, ly, cart_comm, north, south, east, west, col_type);

        // Update sandpile
        update_sandpile(oldh, newh, lx, ly, &localnchange);

        // Global reduction to get total changes
        MPI_Allreduce(&localnchange, &nchange, 1, MPI_INT, MPI_SUM, cart_comm);

        // Copy newh back to oldh
        for (i = 1; i <= lx; i++)
        {
            for (j = 1; j <= ly; j++)
            {
                oldh[i][j] = newh[i][j];
            }
        }

        // Progress Report
        if (step % printfreq == 0)
        {
            // Count sandpiles
            local_sandpiles = 0;
            for (i = 1; i <= lx; i++)
            {
                for (j = 1; j <= ly; j++)
                {
                    if (oldh[i][j] > 0) local_sandpiles++;
                }
            }
            MPI_Reduce(&local_sandpiles, &sandpiles, 1, MPI_INT, MPI_SUM, 0, cart_comm);

            if (rank == 0)
            {
                printf("Step %d: changes = %d, sandpiles = %d\n",
                       step, nchange, sandpiles);
            }
        }

        // Early termination if no changes
        if (nchange == 0)
        {
            if (rank == 0)
            {
                printf("Converged at step %d\n", step);
            }
            maxstep = step;  /* Update for accurate time calculation */
            break;
        }
    }

// Synchronize and stop timer
MPI_Barrier(cart_comm);
end_time = MPI_Wtime();

total_time = end_time - start_time;
time_per_step = total_time / maxstep;

if (rank == 0)
    {
        printf("\nPerformance Results:\n");
        printf("Total time: %.6f seconds\n", total_time);
        printf("Time per step: %.6f seconds\n", time_per_step);
        printf("Steps completed: %d\n", maxstep);
    }

// Collect results on rank 0
collect_results(oldh, height, lx, ly, L, coords, dims, cart_comm);

// Write output file
if (rank == 0)
    {
        sandwritedynamic("sand.ppm", height, L);
        printf("Output written to sand.ppm\n");
    }

// Cleanup
MPI_Type_free(&col_type);
free(oldh);
free(newh);
if (rank == 0) free(height);

MPI_Finalize();
return 0;

}

// Update sandpile according to rules

void update_sandpile(int **oldh, int **newh, int lx, int ly, int *localnchange)
{
int i, j, h;
*localnchange = 0;

    for (i = 1; i <= lx; i++)
    {
        for (j = 1; j <= ly; j++)
        {
            h = oldh[i][j];

            // Sandpiles > MAXH tumble in all directions
            if (h > MAXH) h -= 4;

            // Sandpile grows if neighbours tumble
            if (oldh[i-1][j] > MAXH) h++;
            if (oldh[i+1][j] > MAXH) h++;
            if (oldh[i][j-1] > MAXH) h++;
            if (oldh[i][j+1] > MAXH) h++;

            if (h != oldh[i][j]) (*localnchange)++;

            newh[i][j] = h;
        }
    }
}

// Non-blocking halo exchange with all 4 neighbours

void halo_swap(int **oldh, int lx, int ly, MPI_Comm cart_comm,
               int north, int south, int east, int west, MPI_Datatype col_type){

MPI_Request req[8];


// North/South communication (horizontal rows - contiguous)
// Send top row north, receive from north into top halo
MPI_Isend(&oldh[1][1], ly, MPI_INT, north, 0, cart_comm, &req[0]);
MPI_Irecv(&oldh[0][1], ly, MPI_INT, north, 1, cart_comm, &req[1]);

// Send bottom row south, receive from south into bottom halo
MPI_Isend(&oldh[lx][1], ly, MPI_INT, south, 1, cart_comm, &req[2]);
MPI_Irecv(&oldh[lx+1][1], ly, MPI_INT, south, 0, cart_comm, &req[3]);

// East/West communication (vertical columns - non-contiguous)
// Send left column west, receive from west into left halo
MPI_Isend(&oldh[1][1], 1, col_type, west, 2, cart_comm, &req[4]);
MPI_Irecv(&oldh[1][0], 1, col_type, west, 3, cart_comm, &req[5]);

// Send right column east, receive from east into right halo
MPI_Isend(&oldh[1][ly], 1, col_type, east, 3, cart_comm, &req[6]);
MPI_Irecv(&oldh[1][ly+1], 1, col_type, east, 2, cart_comm, &req[7]);

// Wait for all communications to complete
MPI_Waitall(8, req, MPI_STATUSES_IGNORE);
}

//Collect local results to global array on rank 0. Uses MPI_Reduce approach that generalizes from 1D
void collect_results(int **oldh, int **height, int lx, int ly,
                     int grid_size, int coords[2], int dims[2], MPI_Comm cart_comm) {
int **tmpheight;
int i, j;
int global_i, global_j;
int rank;

MPI_Comm_rank(cart_comm, &rank);

// Allocate temporary array on all processes
tmpheight = (int **) arraymalloc2d(grid_size, grid_size, sizeof(int));

// Zero tmpheight
for (i = 0; i < grid_size; i++)
    {
        for (j = 0; j < grid_size; j++)
        {
            tmpheight[i][j] = 0;
        }
    }

// Copy the local data to correct position in tmpheight
for (i = 0; i < lx; i++)
    {
        for (j = 0; j < ly; j++)
        {
            global_i = coords[0] * lx + i;
            global_j = coords[1] * ly + j;
            tmpheight[global_i][global_j] = oldh[i+1][j+1];
        }
    }

// Sum up all tmpheight arrays to height on rank 0
if (rank == 0)
    {
        MPI_Reduce(&tmpheight[0][0], &height[0][0], grid_size*grid_size, MPI_INT, MPI_SUM, 0, cart_comm);
    }
else
    {
        MPI_Reduce(&tmpheight[0][0], NULL, grid_size*grid_size, MPI_INT, MPI_SUM, 0, cart_comm);
    }
    free(tmpheight);
}
