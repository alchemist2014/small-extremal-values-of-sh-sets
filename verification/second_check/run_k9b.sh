#!/bin/bash
cd "$(dirname "$0")"
rm -rf k9_out k9_done.txt
mkdir -p k9_out
> k9_tasks.txt
for N in $(seq 126 139); do
  cnt=$(./ssearch2 9 4 "$N" exists list | wc -l)
  for i in $(seq 0 $((cnt-1))); do
    echo "$N all $i" >> k9_tasks.txt
  done
done
for N in $(seq 140 146); do
  echo "$N cyclic 0" >> k9_tasks.txt
done
run_one() {
  N=$1; kind=$2; idx=$3
  tag="${N}_${kind}_${idx}"
  if [ "$kind" = "cyclic" ]; then
    out=$(timeout 7200 ./ssearch2 9 4 "$N" exists cyclic "$idx" 2>&1); rc=$?
  else
    out=$(timeout 7200 ./ssearch2 9 4 "$N" exists "$idx" 2>&1); rc=$?
  fi
  if [ $rc -eq 124 ]; then
    echo "TIMEOUT after 7200s for N=$N kind=$kind idx=$idx" > "k9_out/${tag}.txt"
  else
    echo "$out" > "k9_out/${tag}.txt"
  fi
}
export -f run_one
cat k9_tasks.txt | xargs -P 16 -n 3 bash -c 'run_one "$0" "$1" "$2"'
echo DONE > k9_done.txt
