#!/bin/bash
#SBATCH --cpus-per-task=1
#SBATCH --ntasks-per-core=1
#SBATCH --ntasks=24
#SBATCH --nodes=8
#SBATCH --partition=pmain
#SBATCH --priority=2
#SBATCH --time=2
#SBATCH --error=slurm-%x-%j-%u.err
#SBATCH --output=slurm-%x-%j-%u.out
#SBATCH --job-name=matrix_mpi2


module load openmpi
mpirun ../bin/matrix_mpi2

