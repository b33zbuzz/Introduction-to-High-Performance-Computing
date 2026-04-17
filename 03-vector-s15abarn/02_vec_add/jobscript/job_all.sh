#!/bin/bash
#SBATCH --job-name=03_vector_vec_add
#SBATCH --partition=dc-cpu-devel
#SBATCH --account=training2542
#SBATCH --time=00:10:00
#SBATCH --nodes=1
## access to all hardware threads for the job
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=256
#SBATCH --threads-per-core=2
#SBATCH --output=logs/out.%x.%j.log
#SBATCH --error=logs/err.%x.%j.log

echo Job start: $(date)

echo SLURM_JOBID=${SLURM_JOBID}
echo SLURM_JOB_NODELIST=${SLURM_JOB_NODELIST}

# load the necessary modules
source ../build/load_modules.sh
# print the list of loaded modules
module list

for opt in opt0 opt1 opt2 opt3; do
  echo ----------- $opt -----------

  # TODO: pin to core 1, pipe results to ../results/[...]
  srun numactl [....]
    ../build/${opt}/benchmarks/benchmark_vec_add | tee [....]

  echo -----------
  echo
done

echo Job end: $(date)
