#!/bin/bash
#SBATCH --job-name=04_reductions
#SBATCH --partition=dc-cpu-devel
#SBATCH --account=training2542
#SBATCH --time=00:20:00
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

srun --cpus-per-task=256 --threads-per-core=2 \
    ${bdir}/benchmarks/vector_sqnorm_benchmark_sequential | tee ../results/data/vector_sqnorm_sequential.txt

for proc_bind in close spread; do
  for nt in 1 2 4 8 16 32 64 128 256; do
    echo ----------- proc_bind=${proc_bind} nt=${nt} -----------

    export OMP_NUM_THREADS=${nt}
    export OMP_PROC_BIND=${proc_bind}
    
    # when running with 256 threads we pin to hardware threads rather
    # than to cores to prevent the OS from moving threads around
    if [ ${nt} -gt 128 ]; then
      export OMP_PLACES=threads
    else
      export OMP_PLACES=cores
    fi
     
    srun --cpus-per-task=256 --threads-per-core=2 \ 
      ${bdir}/benchmarks/vector_sqnorm_benchmark \
      | tee ../results/data/vector_sqnorm_nt${nt}_${proc_bind}.txt
  
    echo -----------
    echo
  done
done

echo Job end: $(date)
