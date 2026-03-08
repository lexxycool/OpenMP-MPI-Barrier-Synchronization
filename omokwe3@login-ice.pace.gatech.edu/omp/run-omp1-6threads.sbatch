#!/bin/bash
#SBATCH -J omp1-6threads
#SBATCH -N 1 --ntasks-per-node=1 --cpus-per-task=6
#SBATCH --mem-per-cpu=1G
#SBATCH -t 10
#SBATCH -q coc-ice
#SBATCH -o omp1-6threads.out

echo "Started on `/bin/hostname`"

cd ~/omp

module load gcc/12.3.0
export OMP_NUM_THREADS=6

# Compile the barrier implementation
make clean
make all

# Run omp1 barrier with 6 threads
echo "Running omp1 with 6 threads"
./omp1 6
