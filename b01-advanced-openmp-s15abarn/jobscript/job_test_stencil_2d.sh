#!/bin/bash
#SBATCH --account=training2542
#SBATCH --time=00:02:00
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --ntasks-per-node=1
#SBATCH --partition=dc-cpu-devel
#SBATCH --cpus-per-task=256
#SBATCH --threads-per-core=2
#SBATCH --job-name=test_stencil_2d
#SBATCH --output=logs/log_%j_%x.out
#SBATCH --error=logs/log_%j_%x.err

echo $(date)
echo

bdir=../build

source ${bdir}/load_modules.sh

echo
printf "test_stencil_2d_5p \n" 
module list 2>&1 
printf "$(which gcc)\n"
printf "$(gcc --version | grep gcc) \n"
echo 
echo Nodes: ${SLURM_JOB_NODELIST} ntasks: ${SLURM_NTASKS}
echo

test_path=../results/test_logs

mkdir -p ${test_path}

for omp_binding in close spread; do
  for nt in 1 2 4 8 16 32 64 128 256; do
      export OMP_NUM_THREADS=${nt}
      export OMP_PROC_BIND=${omp_binding}
      export OMP_PLACES=cores
      ${bdir}/tests/test_stencil_2d | tee ${test_path}/nt${nt}_${OMP_PROC_BIND}_${OMP_PLACES}.log 
  done
done

echo $(date)
echo
