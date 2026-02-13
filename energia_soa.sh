#!/bin/bash
set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

perf stat -a -r 5 \
  -e power/energy-pkg/,power/energy-cores/,power/energy-ram/ \
  ./out/build/default/soa/Release/render-soa config1.txt scene1.txt output1.ppm

perf stat -a -r 5 \
  -e power/energy-pkg/,power/energy-cores/,power/energy-ram/ \
  ./out/build/default/soa/Release/render-soa config2.txt scene2.txt output2.ppm

perf stat -a -r 5 \
  -e power/energy-pkg/,power/energy-cores/,power/energy-ram/ \
  ./out/build/default/soa/Release/render-soa config3.txt scene3.txt output3.ppm

perf stat -a -r 5 \
  -e power/energy-pkg/,power/energy-cores/,power/energy-ram/ \
  ./out/build/default/soa/Release/render-soa config4.txt scene4.txt output4.ppm
