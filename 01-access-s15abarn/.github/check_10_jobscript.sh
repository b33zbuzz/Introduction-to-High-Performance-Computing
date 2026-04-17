#!/bin/bash
jfile=${1}/sleep_job.sh
grep -e '--job-name' $jfile | grep "test_sleep" && \
grep -e '--time' $jfile | grep "00:01:00" && \
grep -e '--partition' $jfile | grep "dc-cpu-devel" && \
grep -e '--error' $jfile | grep "err.%x.%j.log" && \
grep -e '--output' $jfile | grep "out.%x.%j.log" && \
  test $(grep -e '--nodes' $jfile | awk -F '=' '{print $2}') -eq 1 && \
  test $(grep -e '--ntasks-per-node' $jfile | awk -F '=' '{print $2}') -eq 1 && \
  test $(grep -e '--cpus-per-task' $jfile | awk -F '=' '{print $2}') -eq 128 && \
  test $(grep -e '--threads-per-core' $jfile | awk -F '=' '{print $2}') -eq 1 && \
grep "sleep 10s" $jfile && \
grep 'StdEnv' ${1}/out.*.log && \
grep 'jrc' ${1}/out.*.log
