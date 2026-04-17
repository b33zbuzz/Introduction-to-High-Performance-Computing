#!/bin/bash
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=4
#SBATCH --cpus-per-task=16
#SBATCH --threads-per-core=1
#SBATCH --partition=dc-cpu
#SBATCH --account=training2542
#SBATCH --time=00:02:00
#SBATCH --job-name=busy_n4_t16_tpc1
#SBATCH --output=logs/out.busy_n4_t16_tpc1.%j.log
#SBATCH --error=logs/err.busy_n4_t16_tpc1.%j.log

export OMP_NUM_THREADS=16
export OMP_PLACES=cores
export OMP_PROC_BIND=close

srun ../build/busy
