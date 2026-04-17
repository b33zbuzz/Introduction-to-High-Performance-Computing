#!/bin/bash
#SBATCH --job-name=03_vector_sqmm
#SBATCH --partition=dc-cpu-devel
#SBATCH --account=training2542
#SBATCH --time=00:10:00
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=256
#SBATCH --threads-per-core=2
#SBATCH --output=logs/out.%x.%j.log
#SBATCH --error=logs/err.%x.%j.log

echo Job start: $(date)

echo SLURM_JOBID=${SLURM_JOBID}
echo SLURM_JOB_NODELIST=${SLURM_JOB_NODELIST}

source ../build/load_modules.sh
module list

for opt in opt0 opt1 opt2 opt3; do
  echo ----------- $opt -----------

  for exe in sqmm sqmm_ic; do
    echo =========== $exe =============
    srun --cpu-bind=none numactl -C 2 ../build/${opt}/benchmarks/benchmark_${exe} | tee ../results/output_${opt}_${exe}.txt
    echo ===============================
  done

  echo -----------
  echo
done

echo Job end: $(date)
