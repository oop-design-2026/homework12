/*
 * Homework 12 — main.cpp
 * 이 파일은 수정하지 마세요.
 * problem1.cpp ~ problem3.cpp 의 TODO 를 구현하세요.
 *
 * 문제별 컴파일 / 실행 (채점 방식과 동일):
 *   g++ -std=c++17 -DPROBLEM=1 main.cpp problem1.cpp -o p1
 *   ./p1 Test/case1.txt
 *
 * 세 문제를 한 번에 컴파일 / 실행:
 *   g++ -std=c++17 main.cpp problem1.cpp problem2.cpp problem3.cpp -o hw12_main
 *   ./hw12_main Test/case1.txt
 */
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
using namespace std;

#if !defined(PROBLEM) || PROBLEM == 1
void runProblem1(istream& in);
#endif
#if !defined(PROBLEM) || PROBLEM == 2
void runProblem2(istream& in);
#endif
#if !defined(PROBLEM) || PROBLEM == 3
void runProblem3(istream& in);
#endif

// 테스트 파일에서 "[Problem n]" 줄 아래의 입력만 읽어 온다.
static void runSection(const char* path, int n, void (*run)(istream&)) {
    ifstream fin(path);
    if (!fin) {
        cerr << "Cannot open: " << path << "\n";
        exit(1);
    }
    const string header = "[Problem " + to_string(n) + "]";
    stringstream section;
    string line;
    bool inside = false;
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.rfind("[Problem ", 0) == 0) {
            inside = (line == header);
            continue;
        }
        if (inside) section << line << "\n";
    }
    run(section);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <test_data_file>" << "\n";
        return 1;
    }

#if !defined(PROBLEM) || PROBLEM == 1
    runSection(argv[1], 1, runProblem1);
#endif
#if !defined(PROBLEM) || PROBLEM == 2
    runSection(argv[1], 2, runProblem2);
#endif
#if !defined(PROBLEM) || PROBLEM == 3
    runSection(argv[1], 3, runProblem3);
#endif

    return 0;
}
