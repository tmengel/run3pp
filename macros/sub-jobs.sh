#!/bin/bash

runfile="/sphenix/user/tmengel/run3pp/lists/newruns.list"
listdir="/sphenix/user/tmengel/run3pp/lists"
mem="4GB"
logdir="/sphenix/user/tmengel/run3pp/macros/logs"

runs=($(cat $runfile))


for i in ${!runs[@]}; do
  runNum=${runs[$i]}
  argList="${listdir}/${runNum}.list"
  if [ ! -f $argList ]; then
    echo "Warning: Argument list file $argList does not exist. Skipping run $runNum."
    continue
  fi
  mkdir -p "${logdir}/${runNum}"
  condordir="${logdir}/${runNum}"

  condor_submit f4a.job \
    -a runNum=$runNum \
    -a condorDir=$condordir \
    -a request_memory=$mem  \
    -a argFile=$argList
done


    
