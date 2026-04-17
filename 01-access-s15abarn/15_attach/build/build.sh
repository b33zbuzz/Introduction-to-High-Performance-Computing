#!/bin/bash
source load_modules.sh
./clean.sh
cmake \
  -DCMAKE_BUILD_TYPE=RELEASE \
  ../src
VERBOSE=1 make -j
