/*
 * Problem 2: STL Functors
 * 학번:
 * 이름:
 *
 * 컴파일: g++ -std=c++17 -DPROBLEM=2 main.cpp problem2.cpp -o p2
 * 실행  : ./p2 Test/case1.txt
 */
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
using namespace std;

// ── 제공 Class (수정하지 마세요) ────────────────────────────────
class Student {
    string name_;
    int    id_;
    int    score_;
public:
    Student(const string& name, int id, int score)
        : name_(name), id_(id), score_(score) {}
    const string& getName()  const { return name_; }
    int           getId()    const { return id_; }
    int           getScore() const { return score_; }
};

// ── 제공 Algorithm (수정하지 마세요) ────────────────────────────
// 정렬 코드는 이 함수 하나뿐입니다.
// 정렬 기준은 전달받은 cmp 에 의해서만 달라집니다.
template<typename Compare>
void printSorted(vector<Student> students, Compare cmp) {
    sort(students.begin(), students.end(), cmp);
    for (const auto& s : students)
        cout << s.getName() << " " << s.getId() << " " << s.getScore() << "\n";
}


// ════════════════════════════════════════════════════════════════
//   [Part A] 사용자 정의 Functor 를 설계하고 구현하세요.
//
//   Class 의 선언은 제공되지 않습니다.
//   runner 와 제공 Algorithm 을 "수정하지 않고" 컴파일되며,
//   기대 출력이 나오도록 직접 설계하세요.
//
//   1. ByName / ById / ByScore — Comparison Functor
//      printSorted 와 std::sort 에 전달되어 정렬 기준을 결정합니다.
//
//        printSorted(students, ByName{});    // 이름 오름차순
//        printSorted(students, ById{});      // 학번 오름차순
//        printSorted(students, ByScore{});   // 성적 내림차순, 같은 성적이면 학번 오름차순
//
//      - 강의 자료의 Descending 처럼, 두 Object 를 받아
//        "첫 번째가 앞에 와야 하면 true" 를 반환합니다.
//
//   2. AtLeast — 상태를 가진 Functor
//      생성할 때 정한 기준 점수 이상이면 true 를 반환합니다.
//
//        AtLeast pass(60);
//        pass(75) → true,  pass(59) → false
//        transform(finals.begin(), finals.end(), passed.begin(), AtLeast(60));
//        // finals = {90, 97, 90, 57}  →  passed = {1, 1, 1, 0}
// ════════════════════════════════════════════════════════════════

// TODO: ByName, ById, ByScore, AtLeast



// ════════════════════════════════════════════════════════════════
//   [Part B] 알맞은 STL Functor Object 를 선언하세요.
//
//   아래 4개의 Object 는 runner 에서 Algorithm 에 전달됩니다.
//   직접 Functor 를 만들지 말고, <functional> 이 제공하는 STL Functor 중
//   역할에 맞는 것을 골라 Object 선언을 완성하세요.
//   (강의 자료의  plus<int> add;  minus<int> sub;  와 같은 형태)
//
//     scoreOrder : sort 에 전달 — 점수(int) 를 내림차순으로 정렬
//     addScores  : transform 에 전달 — 같은 위치의 int 두 개를 더함
//     bothTrue   : transform 에 전달 — 같은 위치의 bool 두 개가 모두 true 인지
//     flip       : transform 에 전달 — bool 하나를 받아 반대 값을 반환
//
//   참고: transform 은 두 가지 형태로 사용됩니다.
//     transform(a.begin(), a.end(), b.begin(), out.begin(), f);  // out[i] = f(a[i], b[i])
//     transform(a.begin(), a.end(), out.begin(), f);             // out[i] = f(a[i])
// ════════════════════════════════════════════════════════════════
/* TODO */ scoreOrder;
/* TODO */ addScores;
/* TODO */ bothTrue;
/* TODO */ flip;


// ── runner (수정하지 마세요) ───────────────────────────────────
static void printInts(const char* label, const vector<int>& v) {
    cout << label << ":";
    for (int x : v) cout << " " << x;
    cout << "\n";
}

static void printBools(const char* label, const vector<bool>& v) {
    cout << label << ":";
    for (bool b : v) cout << " " << b;
    cout << "\n";
}

void runProblem2(istream& in) {
    cout << "=== Problem 2: STL Functors ===" << "\n";

    int n;
    in >> n;
    vector<Student> students;
    vector<bool> submitted;
    for (int i = 0; i < n; i++) {
        string name; int id, score, sub;
        in >> name >> id >> score >> sub;
        students.emplace_back(name, id, score);
        submitted.push_back(sub != 0);
    }
    int bonus;
    in >> bonus;

    // [Part 1] 같은 정렬 함수, 다른 Functor
    cout << "[Sort by name]" << "\n";
    printSorted(students, ByName{});
    cout << "[Sort by id]" << "\n";
    printSorted(students, ById{});
    cout << "[Sort by score]" << "\n";
    printSorted(students, ByScore{});

    vector<int> scores;
    for (const auto& s : students) scores.push_back(s.getScore());

    // [Part 2] STL Comparison Functor — 같은 sort, 다른 Functor
    cout << "[less<int> / scoreOrder]" << "\n";
    vector<int> r1 = scores, r2 = scores;
    sort(r1.begin(), r1.end(), less<int>());
    sort(r2.begin(), r2.end(), scoreOrder);
    printInts("less<int> ", r1);
    printInts("scoreOrder", r2);

    // [Part 3] STL Arithmetic Functor
    cout << "[addScores]" << "\n";
    vector<int> bonuses(scores.size(), bonus);
    vector<int> finals(scores.size());
    transform(scores.begin(), scores.end(), bonuses.begin(), finals.begin(), addScores);
    cout << "bonus +" << bonus;
    printInts("", finals);

    // [Part 4] 사용자 정의 Predicate + STL Logical Functor
    cout << "[AtLeast / bothTrue / flip]" << "\n";
    vector<bool> passed(n), eligible(n), retake(n);
    transform(finals.begin(), finals.end(), passed.begin(), AtLeast(60));
    transform(passed.begin(), passed.end(), submitted.begin(), eligible.begin(), bothTrue);
    transform(eligible.begin(), eligible.end(), retake.begin(), flip);
    printBools("passed   ", passed);
    printBools("submitted", submitted);
    printBools("eligible ", eligible);
    cout << "retake   :";
    bool any = false;
    for (int i = 0; i < n; i++) {
        if (retake[i]) {
            cout << " " << students[i].getName();
            any = true;
        }
    }
    if (!any) cout << " (none)";
    cout << "\n";
}
// ─────────────────────────────────────────────────────────────
