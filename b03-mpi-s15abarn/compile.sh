proceed=1

if [ -z "${1}" ]; then
  echo "usage: ./compile.sh <3_x_y>"
  echo "e.g. ./compile.sh 3_1_a will compile src/3_1_a.c to bin/3_1_a"
  proceed=0
fi

if [ $proceed -eq 1 ]; then
  mpicc -mtune=native -march=native -O3 src/${1}.c -o bin/${1} -lm
fi
