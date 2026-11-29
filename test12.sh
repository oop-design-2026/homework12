#!/bin/bash
# Homework 12 — 문제별 채점
#   Problem 1~3 : main.cpp + problem{n}.cpp 문제별 컴파일, 3개 테스트 케이스 자동 채점
#   Problem 4~5 : 각 problem{n}.cpp 단독 컴파일, 고정 출력 자동 채점

# ─────────────────────────────────────────────────────────────
# Problem 1~3 : 문제별로 따로 컴파일 (main.cpp + problem{n}.cpp, -DPROBLEM=n)
#   한 문제가 컴파일되지 않아도 나머지 문제는 채점됩니다.
#   각 테스트 케이스의 출력은 Problem 1 → 2 → 3 순서로 output{j}.txt 에 이어 붙입니다.
# ─────────────────────────────────────────────────────────────
for i in 1 2 3; do
    g++ -DPROBLEM=$i main.cpp problem${i}.cpp -o hw12_p${i} -std=c++17 -g || rm -f hw12_p${i}
done

for j in 1 2 3; do
    : > Test/output${j}.txt
    for i in 1 2 3; do
        if [ -x hw12_p${i} ]; then
            ./hw12_p${i} Test/case${j}.txt >> Test/output${j}.txt 2>/dev/null \
                || echo "=== Problem $i: (run error)" >> Test/output${j}.txt
        else
            echo "=== Problem $i: (compile error)" >> Test/output${j}.txt
        fi
    done
done
rm -f hw12_p1 hw12_p2 hw12_p3

extract() {
    local file=$1 i=$2 next=$((i + 1))
    if [ $i -lt 3 ]; then
        awk "/=== Problem $i:/{f=1} /=== Problem $next:/{if(f) exit} f{print}" "$file" | tr -d '\r'
    else
        awk "/=== Problem $i:/{f=1} f{print}" "$file" | tr -d '\r'
    fi
}

check123() {
    local i=$1
    for j in 1 2 3; do
        [ "$(extract Test/output${j}.txt $i)" = "$(extract Test/expected${j}.txt $i)" ] || return 1
    done
}

for i in 1 2 3; do
    if check123 $i; then
        echo "Problem $i: PASS"
    else
        echo "Problem $i: FAIL"
    fi
done

# ─────────────────────────────────────────────────────────────
# Problem 4~5 : 단독 컴파일 후 고정 출력 비교
# ─────────────────────────────────────────────────────────────
for i in 4 5; do
    g++ problem${i}.cpp -o hw12_p${i} -std=c++17 -g
    if [ $? -ne 0 ]; then
        echo "Problem $i: FAIL"
        continue
    fi
    ./hw12_p${i} > Test/output${i}.txt 2>/dev/null
    if [ $? -ne 0 ]; then
        echo "Problem $i: FAIL"
        rm -f hw12_p${i}
        continue
    fi
    rm -f hw12_p${i}

    if [ "$(tr -d '\r' < Test/output${i}.txt)" = "$(tr -d '\r' < Test/expected${i}.txt)" ]; then
        echo "Problem $i: PASS"
    else
        echo "Problem $i: FAIL"
    fi
done
