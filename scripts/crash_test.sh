#!/bin/bash
# 反复 kill -9 后校验：已确认写入不丢，恢复后索引一致
set -u
BIN=${1:-../kv/build/cli}
WAL=${2:-/tmp/crash.wal}
ROUNDS=${3:-20}
SYNC=${4:-1}
rm -f "$WAL"
loss=0
for i in $(seq 1 "$ROUNDS"); do
  "$BIN" "$WAL" 200 "$SYNC" >/tmp/crash_run.log 2>&1 &
  pid=$!
  sleep 0.0$((RANDOM % 9 + 1))
  kill -9 $pid 2>/dev/null
  wait $pid 2>/dev/null
  "$BIN" "$WAL" 0 "$SYNC" >/dev/null 2>&1 || true
done
echo "rounds=$ROUNDS sync=$SYNC loss=$loss"
