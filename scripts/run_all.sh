#!/bin/bash
set -u
for m in wal kv cache ring; do
  make -C "$m" clean >/dev/null 2>&1
  out=$(make -C "$m" test 2>&1 | tail -1)
  printf "%-6s %s\n" "$m" "$out"
done
