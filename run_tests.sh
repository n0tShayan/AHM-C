#!/bin/sh
# Compiles every test program two ways:
#   1. with our compiler (ahmc -> .s -> gcc -> program)
#   2. directly with gcc
# and checks that both programs print the same thing.

AHMC=./ahmc
[ -f ./ahmc.exe ] && AHMC=./ahmc.exe
if [ ! -f "$AHMC" ]; then
    echo "compiler not found, run build.bat (Windows) or make (Linux) first"
    exit 1
fi

pass=0
fail=0
for src in tests/*.c; do
    name=$(basename "$src" .c)
    $AHMC "$src" -o "tests/$name.s" > /dev/null
    if [ $? -ne 0 ]; then
        echo "FAIL  $name  (ahmc could not compile it)"
        fail=$((fail + 1))
        continue
    fi
    gcc "tests/$name.s" -o "tests/$name.out" 2>/dev/null
    gcc -w "$src" -o "tests/$name.ref" 2>/dev/null
    ours=$("./tests/$name.out")
    ref=$("./tests/$name.ref")
    if [ "$ours" = "$ref" ]; then
        echo "PASS  $name"
        pass=$((pass + 1))
    else
        echo "FAIL  $name  (output is different from gcc)"
        fail=$((fail + 1))
    fi
    rm -f "tests/$name.ref" "tests/$name.ref.exe"
done

echo
echo "error tests (these should be rejected):"
for src in tests/errors/*.c; do
    if $AHMC "$src" > /dev/null; then
        echo "FAIL  $(basename "$src")  (was accepted)"
        fail=$((fail + 1))
    else
        echo "PASS  $(basename "$src")  (rejected)"
        pass=$((pass + 1))
    fi
done

echo
echo "passed: $pass, failed: $fail"
[ $fail -eq 0 ]
