#!/bin/bash
#SBATCH -J omp1-4threads
#SBATCH -N 1 --ntasks-per-node=1 --cpus-per-task=4
#SBATCH --mem-per-cpu=1G
#SBATCH -t 10
#SBATCH -q coc-ice
#SBATCH -o omp1-4threads.out

echo "Started on `/bin/hostname`"

cd ~/omp

module load gcc/12.3.0
export OMP_NUM_THREADS=4

# Compile the barrier implementation
make clean
make all

# Run omp1 barrier with 4 threads
echo "Running omp1 with 4 threads"
./omp1 4
