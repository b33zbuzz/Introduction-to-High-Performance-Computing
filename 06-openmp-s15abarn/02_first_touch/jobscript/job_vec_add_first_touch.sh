#!/bin/bash
#SBATCH --job-name=02_first_touch_vec_add_parallel_first_touch
#SBATCH --partition=dc-cpu-devel
#SBATCH --account=training2542
#SBATCH --time=00:12:00
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=256
#SBATCH --threads-per-core=2
#SBATCH --disable-dcgm
#SBATCH --output=logs/out.%x.%j.log
#SBATCH --error=logs/err.%x.%j.log

echo Job start: $(date)

echo SLURM_JOBID=${SLURM_JOBID}
echo SLURM_JOB_NODELIST=${SLURM_JOB_NODELIST}

source ../build/load_modules.sh
module list 2>&1

for proc_bind in close spread; do
  for nt in 1 2 4 8 16 32 64 128 256; do
    
    echo echo ----------- proc_bind = $proc_bind -------- nt = $nt -------

    export OMP_PLACES=cores
    export OMP_NUM_THREADS=${nt}
    export OMP_PROC_BIND=${proc_bind}
    
    echo OMP_PLACES=${OMP_PLACES}
    echo OMP_NUM_THREADS=${OMP_NUM_THREADS}
    echo OMP_PROC_BIND=${OMP_PROC_BIND}
    
    srun --cpus-per-task=256 --threads-per-core=2 \
      ../build/benchmarks/benchmark_vec_add_first_touch | \
      tee ../results/data/nt${nt}_${proc_bind}_vec_add_first_touch.txt
    
    echo --------------------------------------------------------

  done
done

echo Job end: $(date)
