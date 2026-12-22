#!/bin/sh
set -eu

tool() {
	if command -v "$1" >/dev/null 2>&1; then
		command -v "$1"
	else
		xcrun --find "$1"
	fi
}

root=$(pwd)
profdata=${LLVM_PROFDATA:-$(tool llvm-profdata)}
cov=${LLVM_COV:-$(tool llvm-cov)}
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
trap 'exit 1' HUP INT TERM
cp -R Makefile project tests "$work/"
cd "$work"
make fclean >/dev/null
export LLVM_PROFILE_FILE="$work/%m-%p.profraw"
make CC="${CLANG:-clang}" \
	CFLAGS="-Wall -Wextra -Werror -fprofile-instr-generate -fcoverage-mapping" \
	test-unit
"$profdata" merge -sparse ./*.profraw -o suite.profdata
"$cov" report tests/format_tests -instr-profile=suite.profdata project > report.txt
cat report.txt
"$cov" show tests/format_tests -instr-profile=suite.profdata -format=html \
	-show-branches=count -output-dir="$root/coverage" project
printf 'Report: %s/coverage/index.html\n' "$root"
awk '/^TOTAL[[:space:]]/ {
	if (NF == 13 && $5 > 0 && $8 > 0 && $11 > 0 &&
		$3 == 0 && $6 == 0 && $9 == 0 && $12 == 0)
		complete = 1
}
END { exit !complete }' report.txt
