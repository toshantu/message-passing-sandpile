# MPP Coursework Part 2 - 2D Parallel Sandpile

This repository contains the source code for the Part 2 assessment of the Message-Passing Programming (MPP) course.

The program implements a 2D Abelian sandpile model using a 2D domain decomposition with non-blocking MPI communication.

# Included Files
- sandpile-2d.c: The main 2D parallel program.
- sandpile-2d.h: The header for 2D parallel Program
- sandpile-newbcs: The 2D serial program with periodic and non-periodic boundary conditions 
- sandpile.h: The header file for 2D serial program. 
- sandio.c: Functions for writing .ppm output files.
- arraymalloc.c, arraymalloc.h: Utility functions for dynamic 2D array allocation.
- Makefile: The execution file for 2D parallel program.
- sand-serial.ppm: The output for 2D serial program.
- sand-P*.ppm: The output files for 2D parallel program.
- sandpile-11660435.out: Multi-node job output with 256 processes on 2 nodes.
- sandpile-256.slurm: The slurm batch job for multi-node run.
- slurm-11667312.out: The output file for the slurm job. 



## How to Build

The project uses a Makefile to automate compilation on ARCHER2. The Makefile supports building both the 2D parallel implementation and the serial reference code.

### Build Commands

**Build the 2D parallel executable (default):**

make

This compiles `sandpile-2d` using the MPI compiler.

**Build both parallel and serial executables:**

make both

This compiles both `sandpile-2d` (parallel) and `sandpile-newbcs` (serial reference).

**Clean build artifacts:**

make clean

Removes all executables and object files.

**Recommended build workflow:**

make clean && make

or

make clean && make both



# How to Run the program

**To run the 2d parallel program with interactive allocation use the following commands**

salloc --nodes=1 --ntasks-per-node=128 --time=00:20:00 --partition=standard --qos=standard

**To run on 4 Processes, Use the following command**

srun -n 4 ./sandpile-2d 256


**For Multi-Node run, use the following command**

salloc --nodes=2 --ntasks-per-node=128 --time=00:20:00 --partition=standard --qos=short

**To run on 256 Processes, use the following command**

srun -n 256 ./sandpile-2d 256


**To run the 2D serial code after compilation, use the following command**

./sandpile-newbcs 256


**Batch Job**

To run the code on multiple nodes using a batch job, use the provided SLURM script, use the following command to run the script

sbatch sandpile-256.slurm

To view the output from job, use the following command

cat slurm-JOBID.out






