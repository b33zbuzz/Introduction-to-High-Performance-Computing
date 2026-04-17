#!/bin/bash

#SBATCH --account=training2542
##SBATCH --account=zam
#SBATCH --time=00:05:00
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --ntasks-per-node=1
#SBATCH --partition=dc-gpu-devel
#SBATCH --gres=gpu:1
#SBATCH --job-name=jacobi_gpu_cuda
#SBATCH --output=logs/log_%j_%x.out
#SBATCH --error=logs/log_%j_%x.err

echo Job start: $(date)
echo

bdir=build
source ${bdir}/load_modules.sh

echo
printf "2D jacobi on GPU using CUDA \n" 

#Environment
module list 2>&1 
printf "$(which gcc)\n"
printf "$(gcc --version | grep gcc) \n"
echo

#Compilation
srcname="jacobi_gpu_cuda"   #file name
src="src/$srcname.cu"
exe="bin/$srcname.o"
comp="nvcc -O3 -arch=sm_80 -Xcompiler -fopenmp $src -o $exe"
echo "Compiled with: " $comp
$comp


#Nodes used
echo SLURM_JOB_ID: ${SLURM_JOB_ID}
echo Nodes: ${SLURM_JOB_NODELIST} ntasks: ${SLURM_NTASKS}

#Run parameters
runpar="--threads-per-core=1 --cpu-freq=22500000-22500000:performance" 
echo ${runpar} ${exe} " {size_N}" 
echo "================================= "
echo "N   MLUPs/sec"
echo "---------------"

  # Problem size N
  start=100
  end=20000
  factor=1.2
  
  
  val=$start
  while [ $val -le $end ]; do
    #scale, then round to nearest integer
    val=$(echo "$val * $factor" | bc -l)
    val=$(printf "%.0f" "$val")

    size_N=$val
  
    srun ${runpar} ${exe} ${size_N}  
  done
  echo " "

echo Job end: $(date)
echo
