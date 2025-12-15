#!/bin/bash
### Set up the environment for the job ###
INSTALL_DIR=/sphenix/user/tmengel/run3pp/install
source /opt/sphenix/core/bin/sphenix_setup.sh -n new
source $OPT_SPHENIX/bin/setup_local.sh $INSTALL_DIR

FILE="$1"
RUNNUM="$2"
OUTBASE="/sphenix/tg/tg01/jets/tmengel/run3pp/new_newcdbtag_v008/${RUNNUM}"
mkdir -p $OUTBASE
FILEBASENAME=$(basename "$FILE")
OUTFILE="${OUTBASE}/${FILEBASENAME/DST_CALOFITTING/AnaTree}"

cd "/sphenix/user/tmengel/run3pp/macros" || exit 1
NEVENTS=-1

root -b -l -q "Fun4All.C($NEVENTS, \"$FILE\", \"$OUTFILE\")"
ROOT_EXIT_CODE=$?
if [[ $ROOT_EXIT_CODE -ne 0 ]]; then
    echo "ERROR: Fun4All execution failed with exit code $ROOT_EXIT_CODE"
    exit "$ROOT_EXIT_CODE"
else
    echo "Fun4All executed successfully."
fi

