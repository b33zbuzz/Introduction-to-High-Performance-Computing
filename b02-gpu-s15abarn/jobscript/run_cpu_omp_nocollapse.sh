#!/bin/bash

#SBATCH --account=training2542
#SBATCH --time=00:30:00
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --ntasks-per-node=1
#SBATCH --partition=dc-cpu-devel
#SBATCH --threads-per-core=1
#SBATCH --job-name=jacobi_cpu_omp_nocollapse
#SBATCH --output=logs/log_%j_%x.out
#SBATCH --error=logs/log_%j_%x.err


echo Job start: $(date)
echo

bdir=build
source ${bdir}/load_modules.sh

echo
printf "2D jacobi on CPU \n" 

#Environment
module list 2>&1 
printf "$(which gcc)\n"
printf "$(gcc --version | grep gcc) \n"
echo

#Compilation
srcname="jacobi_cpu_omp_nocollapse"   #file name
src="src/$srcname.c"
exe="bin/$srcname.o"
comp="gcc -lm -O3 -fopenmp $src -o $exe"
echo "Compiled with: " $comp
$comp


#Nodes used
echo SLURM_JOB_ID: ${SLURM_JOB_ID}
echo Nodes: ${SLURM_JOB_NODELIST} ntasks: ${SLURM_NTASKS}

#Core binding with best obtained performance
export OMP_PROC_BIND=close
export OMP_PLACES=cores
echo "OMP_PROC_BIND=" $OMP_PROC_BIND "; OMP_PLACES=" $OMP_PLACES

#Run parameters
runpar="--threads-per-core=1 --cpu-freq=22500000-22500000:performance --cpus-per-task=" 
echo ${runpar} " {nthread}" ${exe} " {size_N}" 
echo "================================= "

for nth in 64 48 32 16; do
  export OMP_NUM_THREADS=$nth
  echo "OMP_NUM_THREADS=$nth"
  echo "N   MLUPs/sec"
  echo "---------------"

  # Problem size N
  start=100
  end=8000
  factor=1.2
  
  
  val=$start
  while [ $val -le $end ]; do
    #scale, then round to nearest integer
    val=$(echo "$val * $factor" | bc -l)
    val=$(printf "%.0f" "$val")

    size_N=$val
  
    srun ${runpar}${nth} ${exe} ${size_N}  
  done
  echo " "
done

echo Job end: $(date)
echo
