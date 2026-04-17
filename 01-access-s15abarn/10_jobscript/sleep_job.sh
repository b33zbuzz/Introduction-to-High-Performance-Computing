#!/bin/bash
#SBATCH --job-name=test_sleep
#SBATCH --account=training2542
#SBATCH --partition=dc-cpu-devel
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=128
#SBATCH --threads-per-core=1
#SBATCH --time=00:01:00
#SBATCH --output=out.%x.%j.log
#SBATCH --error=err.%x.%j.log

echo "Job started at: $(date)"
echo "Job ID: ${SLURM_JOBID}"
echo "Running on nodes: ${SLURM_JOB_NODELIST}"
echo "--- Loaded Modules ---"
module list 2>&1
echo "----------------------"
srun sleep 10s
echo "Job finished at: $(date)"
