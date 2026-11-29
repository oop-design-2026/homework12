/*
 * Problem 1: Functor (Function Object)
 * 학번:
 * 이름:
 *
 * 컴파일: g++ -std=c++17 -DPROBLEM=1 main.cpp problem1.cpp -o p1
 * 실행  : ./p1 Test/case1.txt
 */
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
using namespace std;

// ── 제공 Algorithm (수정하지 마세요) ────────────────────────────
// "호출할 수 있는 것" 을 Template Parameter 로 받는 Algorithm 들입니다.
// 일반 함수(Function Pointer) 와 Functor 를 구분하지 않고 받습니다.

// v 의 모든 원소 x 를 f(x) 로 바꾼다.
template<typename Func>
void applyEach(vector<int>& v, Func f) {
    for (auto& x : v) x = f(x);
}

// pred(x) 가 true 인 원소의 개수를 센다.
template<typename T, typename Pred>
int countIf(const vector<T>& v, Pred pred) {
    int cnt = 0;
    for (const auto& x : v)
        if (pred(x)) ++cnt;
    return cnt;
}

int square(int x) { return x * x; }


// ════════════════════════════════════════════════════════════════
//   아래 5개의 Functor 를 설계하고 구현하세요.
//
//   Class 의 선언은 제공되지 않습니다.
//   아래 runner 와 제공 Algorithm 을 "수정하지 않고" 컴파일되며,
//   기대 출력이 나오도록 다음을 직접 결정하세요.
//     - 어떤 값을 Member Variable 로 기억해야 하는지
//     - Constructor 의 형태
//     - operator() 의 Parameter / Return Type
//     - Class Template 이어야 하는지
//
//   참고: square 같은 일반 함수는 값을 기억할 수 없으므로,
//         "입력으로 받은 k 를 곱하는 함수" 를 미리 만들어 둘 수 없습니다.
//         Functor 는 Object 마다 자신의 상태(Member Variable) 를 가지므로
//         실행 중에 정해진 값을 기억한 채로 함수처럼 호출될 수 있습니다.
// ════════════════════════════════════════════════════════════════
//
//   1. Multiplier / Adder
//      생성할 때 정한 수를 곱하는 / 더하는 Functor.
//      같은 Class 로 만든 Object 라도 서로 다른 값을 기억합니다.
//
//        Multiplier twice(2);   twice(7)  → 14
//        Multiplier times3(3);  times3(7) → 21
//        Adder plus10(10);      plus10(7) → 17
//        applyEach(v, Adder(-1));            // 임시 Object 를 바로 전달
//
//   2. Accumulator
//      호출될 때마다 전달받은 값을 누적하는 Functor.
//      호출 결과는 "지금까지의 누적 합" 입니다.
//      total() 은 누적 합, count() 는 호출 횟수를 반환합니다.
//
//        Accumulator acc;
//        acc(4);   // 4
//        acc(-2);  // 2
//        acc(7);   // 9
//        acc.total() → 9,  acc.count() → 3
//
//   3. CloserTo
//      std::sort 에 전달하는 비교 Functor.
//      생성할 때 정한 기준값(target) 에 가까운 수가 앞에 오도록 정렬합니다.
//      거리가 같으면 더 작은 수가 앞에 옵니다.
//
//        vector<int> v = {4, -2, 7, 1, 10};
//        sort(v.begin(), v.end(), CloserTo(4));
//        // v = {4, 1, 7, -2, 10}
//
//   4. InRange<T>
//      값이 [lo, hi] 범위(양 끝 포함) 안에 있는지 판단하는 Functor.
//      하나의 정의로 int, double, string 을 모두 지원해야 합니다.
//
//        InRange<int> r(0, 5);              r(3) → true,  r(6) → false
//        InRange<string> s("b", "h");       s("cherry") → true
//        countIf(data, r);                  // 범위 안 원소의 개수
//
// ════════════════════════════════════════════════════════════════

// TODO: Multiplier, Adder, Accumulator, CloserTo, InRange<T>



// ── runner (수정하지 마세요) ───────────────────────────────────
static void printInts(const char* label, const vector<int>& v) {
    cout << label << ":";
    for (int x : v) cout << " " << x;
    cout << "\n";
}

void runProblem1(istream& in) {
    cout << "=== Problem 1: Functor ===" << "\n";

    int k, n;
    in >> k >> n;
    vector<int> data(n);
    for (auto& x : data) in >> x;
    int target, lo, hi;
    in >> target >> lo >> hi;

    // [Part 1] 같은 Class, 서로 다른 상태
    cout << "[Multiplier / Adder]" << "\n";
    Multiplier twice(2);
    Multiplier timesK(k);
    Adder plus10(10);
    cout << "twice(7) = " << twice(7) << "\n";
    cout << "timesK(7) = " << timesK(7) << "\n";
    cout << "plus10(7) = " << plus10(7) << "\n";

    // [Part 2] 같은 Algorithm 에 Function Pointer 와 Functor 를 전달
    cout << "[applyEach]" << "\n";
    vector<int> a = data, b = data, c = data;
    applyEach(a, square);
    applyEach(b, timesK);
    applyEach(c, Adder(-1));
    printInts("square", a);
    printInts("timesK", b);
    printInts("minus1", c);

    // [Part 3] 호출 사이에 유지되는 상태
    cout << "[Accumulator]" << "\n";
    Accumulator acc;
    cout << "running:";
    for (int x : data) cout << " " << acc(x);
    cout << "\n";
    cout << "total = " << acc.total() << ", count = " << acc.count() << "\n";

    // [Part 4] 상태(기준값) 를 가진 비교 Functor
    cout << "[CloserTo]" << "\n";
    vector<int> d = data;
    sort(d.begin(), d.end(), CloserTo(target));
    cout << "closer to " << target << ":";
    for (int x : d) cout << " " << x;
    cout << "\n";

    // [Part 5] Class Template Functor
    cout << "[InRange<T>]" << "\n";
    InRange<int> inRange(lo, hi);
    cout << "data in [" << lo << ", " << hi << "] = " << countIf(data, inRange) << "\n";
    vector<double> temps = {36.2, 36.9, 37.8, 38.5, 35.9, 37.5};
    cout << "normal temps = " << countIf(temps, InRange<double>(36.0, 37.5)) << "\n";
    vector<string> words = {"apple", "banana", "cherry", "grape", "kiwi"};
    InRange<string> bToH("b", "h");
    cout << "words in [b, h] = " << countIf(words, bToH) << "\n";
}
// ─────────────────────────────────────────────────────────────
