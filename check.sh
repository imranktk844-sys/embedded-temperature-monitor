#!/bin/sh
set -eu
cd "$(dirname "$0")"
build_dir=$(mktemp -d)
trap 'rm -rf "$build_dir"' EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
cxx=${CXX:-c++}
compile() { "$cxx" -std=c++17 -Wall -Wextra -Werror "$@"; }
compile tests.cpp -o "$build_dir/core"
compile -Ihost_test host_test/adapter_tests.cpp -o "$build_dir/adapter"
compile demo.cpp -o "$build_dir/demo"
"$build_dir/core"
"$build_dir/adapter"
cmp monitor.hpp esp32_room_monitor/monitor.hpp
reject() {
    rc=0
    "$build_dir/demo" "$1" >"$build_dir/invalid.out" 2>&1 || rc=$?
    if [ "$rc" -ne 2 ]; then
        echo "Expected exit 2 for rejected input; got $rc" >&2
        cat "$build_dir/invalid.out" >&2
        exit 1
    fi
}
reject invalid
reject 12600
echo 'All host checks passed. No physical hardware was tested.'
