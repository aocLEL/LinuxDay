#!/bin/bash
#SBATCH --cpus-per-task=1
#SBATCH --ntasks-per-core=1
#SBATCH --ntasks=1
#SBATCH --nodes=1
#SBATCH --partition=pmain
#SBATCH --priority=2
#SBATCH --time=2
#SBATCH --error=slurm-%x-%j-%u.err
#SBATCH --output=slurm-%x-%j-%u.out
#SBATCH --job-name=matrix_single



../bin/matrix_single

