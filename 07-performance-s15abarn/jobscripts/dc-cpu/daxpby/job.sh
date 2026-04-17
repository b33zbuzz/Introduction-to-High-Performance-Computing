#!/bin/bash
#SBATCH --job-name=daxpby-cpu
#SBATCH --account=training2542
#SBATCH --partition=dc-cpu-devel
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=128
#SBATCH --threads-per-core=1
#SBATCH --exclusive
#SBATCH --time=00:05:00

echo -n "Job start: "
date

echo "Report: Slurm Configuration"
echo "Job ID: ${SLURM_JOB_ID}"

echo "Node list: ${SLURM_JOB_NODELIST}"
echo "Node cabinets and electric groups"

scontrol show nodes ${SLURM_JOB_NODELIST} | grep -i activefeatures | sort -u

bdir=../../../build/dc-cpu
edir=${bdir}/daxpby

source ${bdir}/load_modules.sh

module list 2>&1

exes=( daxpby daxpby_kokkos_kernels )

export OMP_NUM_THREADS=128
export OMP_PLACES=cores
export OMP_PROC_BIND=spread

for exe in ${exes[@]}; do
  echo
  echo $exe
  srun \
    --cpus-per-task=128 \
    --threads-per-core=1 \
    ${edir}/${exe} | tee ../../../results/dc-cpu/${exe}_${SLURM_JOB_ID}.txt
  echo
  echo
done

echo -n "Job end: "
date
