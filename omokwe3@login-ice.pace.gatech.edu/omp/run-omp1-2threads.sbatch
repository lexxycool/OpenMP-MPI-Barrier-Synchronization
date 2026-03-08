#!/bin/bash
#SBATCH -J omp1-2threads
#SBATCH -N 1 --ntasks-per-node=1 --cpus-per-task=2
#SBATCH --mem-per-cpu=1G
#SBATCH -t 10
#SBATCH -q coc-ice
#SBATCH -o omp1-2threads.out

echo "Started on `/bin/hostname`"

cd ~/omp

module load gcc/12.3.0
export OMP_NUM_THREADS=2

# Compile the barrier implementation
make clean
make all

# Run omp1 barrier with 2 threads
echo "Running omp1 with 2 threads"
./omp1 2
