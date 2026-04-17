#!/bin/bash
#SBATCH --account=training2542
#SBATCH --time=00:02:00
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --ntasks-per-node=1
#SBATCH --partition=dc-cpu-devel
#SBATCH --cpus-per-task=256
#SBATCH --threads-per-core=2
#SBATCH --job-name=cg_solve
#SBATCH --output=logs/log_%j_%x.out
#SBATCH --error=logs/log_%j_%x.err

echo Job start: $(date)
echo

bdir=../build/

source ${bdir}/load_modules.sh

echo
printf "cg_solve \n" 
module list 2>&1 
printf "$(which gcc)\n"
printf "$(gcc --version | grep gcc) \n"
echo 
echo SLURM_JOB_ID: ${SLURM_JOB_ID}
echo Nodes: ${SLURM_JOB_NODELIST} ntasks: ${SLURM_NTASKS}
echo

for omp_binding in spread; do
  first=1
  for nt in 128; do
    export OMP_NUM_THREADS=${nt}
    export OMP_PROC_BIND=${omp_binding}
    export OMP_PLACES=cores
    for size in 4096 8192; do
      echo Running CG for size=${size}
      ${bdir}/programs/cg_solve -s ${size} 
      echo
    done
  done
done

echo Job end: $(date)
echo
