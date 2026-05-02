#!/bin/bash
#SBATCH --job-name=sandpile
#SBATCH --nodes=2
#SBATCH --ntasks-per-node=128
#SBATCH --time=00:20:00
#SBATCH --partition=standard
#SBATCH --qos=short

module load cray-mpich

echo "Job ID: $SLURM_JOB_ID"
echo "Running on nodes: $SLURM_NODELIST"
echo "Number of nodes: $SLURM_NNODES"
echo "Number of tasks: $SLURM_NTASKS"

srun -n 256 ./sandpile-2d 256
