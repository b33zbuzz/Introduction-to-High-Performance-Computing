#!/bin/bash
#SBATCH --job-name=busy_n8_t32_tpc2
#SBATCH --partition=dc-cpu-devel
#SBATCH --account=training2542
#SBATCH --time=00:03:00
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=8
#SBATCH --cpus-per-task=32
#SBATCH --threads-per-core=2
#SBATCH --output=logs/out.%x.%j.log
#SBATCH --error=logs/err.%x.%j.log

echo Job start: $(date)

echo SLURM_JOBID=${SLURM_JOBID}
echo SLURM_JOB_NODELIST=${SLURM_JOB_NODELIST}

source ../build/load_modules.sh

export OMP_NUM_THREADS=32
export OMP_PLACES=threads
export OMP_PROC_BIND=close

srun ../build/busy

echo Job end: $(date)
