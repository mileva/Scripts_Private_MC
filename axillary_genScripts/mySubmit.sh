#!/bin/bash
# Ussage:
#   bash mySubmit.sh                  # jobs 0..149
#   bash mySubmit.sh 0 9              # jobs 0..9
#   JOBS="900 901" bash mySubmit.sh  # selected jobs
#   MAX_JOBS=20 bash mySubmit.sh      # another number of parallel jobs

PREFIX=dirlhegs
CFG=runLHEGS_nanoGen.py
FIRST=${1:-0}
LAST=${2:-149}
JOBS=${JOBS:-$(seq $FIRST $LAST)}
MAX_JOBS=${MAX_JOBS:-30}
MAX_TRIES=${MAX_TRIES:-3}
SEED_MAX=100000000          # maximal seed to be used. Above this the run might crash.
EVENTS_PER_JOB=10000
LUMI_STEP=1000
STAGGER=30                  # time delay petween jobs starts
SEEDFILE=seeds_used.txt
STATUS=job_status.txt

command -v cmsRun >/dev/null || { echo "ERROR: cmsRun not found (cmsenv?)"; exit 1; }
[ -f "$CFG" ] || { echo "ERROR: $CFG not found"; exit 1; }

for i in $JOBS; do
  if [ -e "${PREFIX}_${i}" ]; then
    echo "ERROR: ${PREFIX}_${i} already exists - move it away first"; exit 1
  fi
done
mkdir -p failed
touch "$SEEDFILE"

new_seed() {   # $1 = job enumeration; print the seed, that was not used and store it
  local s
  while :; do
    s=$(shuf -i 1-$SEED_MAX -n 1)
    grep -q " $s\$" "$SEEDFILE" && continue
    echo "$1 $s" >> "$SEEDFILE"
    echo "$s"; return
  done
}

run_job() {
  local i=$1 try seed rc
  local dir=${PREFIX}_$i
  local log=ntuple${i}.log
  for try in $(seq 1 $MAX_TRIES); do
    seed=$(new_seed $i)
    mkdir "$dir" || return 1
    cp "$CFG" "$dir"/
    ( cd "$dir" && cmsRun "$CFG" \
        eventN=$((i*EVENTS_PER_JOB+1)) \
        lumi=$((i*LUMI_STEP+1)) \
        seed=$seed \
        outputLabel=file:LHEGS_nanogen_${i}.root > "$log" 2>&1 )
    rc=$?
    if [ $rc -eq 0 ] && grep -q 'After matching: total cross section' "$dir/$log"; then
      echo "$(date +%F_%T) job=$i seed=$seed try=$try OK" >> "$STATUS"
      return 0
    fi
    echo "$(date +%F_%T) job=$i seed=$seed try=$try FAILED rc=$rc" >> "$STATUS"
    mv "$dir" "failed/${dir}_try${try}_seed${seed}"
  done
  echo "$(date +%F_%T) job=$i GAVE UP after $MAX_TRIES tries" >> "$STATUS"
  return 1
}

for i in $JOBS; do
  while [ "$(jobs -r | wc -l)" -ge "$MAX_JOBS" ]; do sleep 10; done
  run_job $i &
  sleep $STAGGER
done
wait

echo "Done. OK: $(grep -c ' OK$' $STATUS)  gave up: $(grep -c 'GAVE UP' $STATUS)" >> "$STATUS"
tail -1 "$STATUS"

