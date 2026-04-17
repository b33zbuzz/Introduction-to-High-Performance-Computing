#!/bin/bash
#SBATCH --job-name=dgemm-gpu
#SBATCH --account=training2542
#SBATCH --partition=dc-gpu-devel
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=128
#SBATCH --threads-per-core=1
#SBATCH --exclusive
#SBATCH --gres=gpu:4
#SBATCH --time=00:25:00

echo -n "Job start: "
date

echo "Report: Slurm Configuration"
echo "Job ID: ${SLURM_JOBID}" 
echo "Node list: ${SLURM_JOB_NODELIST}"
echo "Node cabinets and electric groups"

scontrol show nodes ${SLURM_JOB_NODELIST} | grep -i activefeatures | sort -u

bdir=../../../build/dc-gpu
edir=${bdir}/dgemm

source ${bdir}/load_modules.sh

module list 2>&1

exes=( dgemm_naive dgemm_md dgemm_loop_interchange dgemm_kokkos_kernels )

export CUDA_VISIBLE_DEVICES=0,1,2,3
export OMP_NUM_THREADS=128
export OMP_PLACES=cores
export OMP_PROC_BIND=spread

for exe in ${exes[@]}; do 
  echo
  echo $exe
  srun \
    --cpus-per-task=128 \
    --threads-per-core=1 \
    --gres=gpu:4 \
    ${edir}/${exe} | tee ../../../results/dc-gpu/${exe}_${SLURM_JOB_ID}.txt
  echo
  echo
done

echo -n "Job end: "
date
