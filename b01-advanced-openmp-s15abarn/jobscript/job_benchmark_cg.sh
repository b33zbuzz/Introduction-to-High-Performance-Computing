#!/bin/bash
#SBATCH --account=training2542
#SBATCH --time=00:15:00
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --ntasks-per-node=1
#SBATCH --partition=dc-cpu-devel
#SBATCH --cpus-per-task=256
#SBATCH --threads-per-core=2
#SBATCH --job-name=benchmark_cg
#SBATCH --output=logs/log_%j_%x.out
#SBATCH --error=logs/log_%j_%x.err

echo Job start: $(date)
echo

bdir=../build/

source ${bdir}/load_modules.sh

echo
printf "benchmark_cg \n" 
module list 2>&1 
printf "$(which gcc)\n"
printf "$(gcc --version | grep gcc) \n"
echo 
echo SLURM_JOB_ID: ${SLURM_JOB_ID}
printf Nodes: ${SLURM_JOB_NODELIST} ntasks: ${SLURM_NTASKS}
echo

for omp_binding in close spread; do
  outfile=../results/benchmark_cg_${omp_binding}_${SLURM_JOB_ID}.dat
  
  header_flag="-p"
  for nt in 32 64 128 256; do
    for size in 32 48 64 96 128 192 256 384 512 768 1024 1536 2048 3072 4096 6144 8192 12288 16384; do
      export OMP_NUM_THREADS=${nt}
      export OMP_PROC_BIND=${omp_binding}
      export OMP_PLACES=cores
      # first call prints the header
      ${bdir}/benchmarks/benchmark_cg ${header_flag} -s ${size} | tee -a ${outfile}
      # subsequent calls append to result file without a header
      header_flag=""
    done
  done
done

echo Job end: $(date)
echo
