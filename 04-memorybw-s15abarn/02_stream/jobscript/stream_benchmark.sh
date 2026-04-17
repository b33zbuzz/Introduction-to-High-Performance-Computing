#!/bin/bash
#SBATCH --job-name=02_stream_benchmark
#SBATCH --partition=dc-cpu-devel
#SBATCH --account=training2542
#SBATCH --time=00:02:00
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=256
#SBATCH --threads-per-core=2
#SBATCH --output=logs/out.%x.%j.log
#SBATCH --error=logs/err.%x.%j.log

echo Job start: $(date)

echo SLURM_JOBID=${SLURM_JOBID}
echo SLURM_JOB_NODELIST=${SLURM_JOB_NODELIST}

bdir=../build

source ${bdir}/load_modules.sh
module list 2>&1 

for kernel in copy scale add triad; do
  echo ----------- $kernel -----------
  
  # we use numactl to pin the process to the core with ID '2'
  # and instruct srun to not do any pinning of its own
  srun --cpu-bind=none numactl -C 2 \
    ${bdir}/benchmarks/stream_benchmark --kernel ${kernel} \
    | tee ../results/${kernel}.txt

  echo -----------
  echo
done

echo Job end: $(date)
