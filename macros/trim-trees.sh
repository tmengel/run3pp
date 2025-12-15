#!/bin/bash

filelist="treefiles.list"
outdir="/sphenix/tg/tg01/jets/tmengel/run3pp/new_newcdbtag_v008/trimmed"
mkdir -p $outdir
for file in $(cat $filelist); do
  filebase=$(basename $file .root)
  pathdir=$(dirname $file)
  runnumber=${pathdir##*/}  # extract run number from path
  rundir="$outdir/${runnumber}"
  mkdir -p "$rundir"
  outfile="$rundir/${filebase}.root"
  echo "Processing $file -> $outfile"
  root -l -q -b "TrimTrees.C(\"$file\", \"$outfile\")"
  EXIT_CODE=$?
  if [[ $EXIT_CODE -ne 0 ]]; then
      echo "ERROR: TrimTrees execution failed for $file with exit code $EXIT_CODE"
      exit "$EXIT_CODE"
  fi
done 
