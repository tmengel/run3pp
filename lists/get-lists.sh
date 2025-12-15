#!/bin/bash

runlist="$1"
if [ -z "$runlist" ]; then
  echo "Usage: $0 <runs_file> [output_directory] [dstype] [dataset] [prodtag] [datadir]"
  exit 1
fi

# if second argument is provided, use it as output file
listdir=${2:-"$(pwd)"}
dstype=${3:-"DST_CALOFITTING"}
dataset=${4:-"run3pp"}
prodtag=${5:-"new_newcdbtag_v008"}
datadir=${6:-"/sphenix/lustre01/sphnxpro/production2/run3pp/physics/calofitting/new_newcdbtag_v008/"}

runs=$(cat "$runlist")
for run in $runs; do
  outfile="${listdir}/${run}.list"
  echo "Creating list for run $run: $outfile"
  wildcard="${dstype}*${dataset}*${prodtag}*${run}*.root"
  find "${datadir}" -type f -name "${wildcard}" | sort -u > "$outfile"
done
