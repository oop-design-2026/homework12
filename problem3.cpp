/*
 * Problem 3: STL Container Adapters
 * 학번:
 * 이름:
 *
 * 컴파일: g++ -std=c++17 -DPROBLEM=3 main.cpp problem3.cpp -o p3
 * 실행  : ./p3 Test/case1.txt
 */
#include <iostream>
#include <string>
#include <vector>
#include <deque>
#include <list>
#include <stack>
#include <queue>
using namespace std;

// ════════════════════════════════════════════════════════════════
//   TextEditor<Container> Class Template 을 설계하고 구현하세요.
//
//   단어를 입력(type) 하고, 실행 취소(undo) / 다시 실행(redo) 할 수 있는
//   간단한 편집기입니다. 편집 이력은 std::stack 으로 관리합니다.
//
//   Class 의 선언은 제공되지 않습니다.
//   runner 의 runEditor() 를 "수정하지 않고" 컴파일되며 기대 출력이 나오도록
//   Member Variable 과 Member Function 을 직접 설계하세요.
//
//   Template Parameter Container 는 stack 의 Underlying Container 입니다.
//   runner 는 같은 명령을 아래 세 가지로 실행하며, 결과는 모두 같아야 합니다.
//     TextEditor<deque<string>>   TextEditor<vector<string>>   TextEditor<list<string>>
//
//   runner 에서의 사용:
//     editor.type(word)     word 를 텍스트 끝에 추가
//                           (텍스트가 비어 있으면 word 만, 아니면 " " + word)
//     editor.undo()         직전 상태로 되돌림. 되돌릴 이력이 없으면 false
//     editor.redo()         undo 한 것을 다시 실행. 다시 실행할 이력이 없으면 false
//     editor.text()         현재 텍스트
//     editor.undoCount()    undo 가능한 횟수
//     editor.redoCount()    redo 가능한 횟수
//
//   동작 규칙:
//     - 여러 번 undo 하면 가장 최근 상태부터 차례로 되돌아갑니다.
//     - undo 한 내용은 redo 로 다시 복구할 수 있습니다.
//     - 새로운 type 이 일어나면 redo 이력은 모두 사라집니다.
//
//   실행 예:
//     type Hello -> "Hello" (undo=1, redo=0)
//     type World -> "Hello World" (undo=2, redo=0)
//     undo -> "Hello" (undo=1, redo=1)
//     type C++ -> "Hello C++" (undo=2, redo=0)    ← redo 이력이 사라짐
//     redo -> nothing to redo
// ════════════════════════════════════════════════════════════════

// TODO: TextEditor<Container>



// ════════════════════════════════════════════════════════════════
//   JobQueue<Container> Class Template 을 설계하고 구현하세요.
//
//   도착한 순서대로 작업을 처리하는 작업 대기열입니다.
//   대기열은 std::queue 로 관리합니다. (FIFO)
//
//   Class 의 선언은 제공되지 않습니다.
//   runner 의 runJobs() 를 "수정하지 않고" 컴파일되며 기대 출력이 나오도록
//   Member Variable 과 Member Function 을 직접 설계하세요.
//
//   Template Parameter Container 는 queue 의 Underlying Container 입니다.
//   runner 는 같은 명령을 아래 두 가지로 실행하며, 결과는 모두 같아야 합니다.
//     JobQueue<deque<Job>>   JobQueue<list<Job>>
//   (강의 자료처럼 queue 는 vector 를 Underlying Container 로 사용할 수 없습니다.)
//
//   runner 에서의 사용:
//     jobs.add(job)         job 을 대기열 맨 뒤에 추가
//     jobs.runNext()        대기열 맨 앞의 작업을 꺼내 처리하고, 처리한 Job 을 반환
//                           처리한 작업의 time 만큼 현재 시각이 증가합니다.
//                           (대기열이 비어 있을 때는 호출되지 않습니다.)
//     jobs.front()          대기열 맨 앞의 Job
//     jobs.back()           대기열 맨 뒤의 Job
//     jobs.size()           대기 중인 작업 수
//     jobs.empty()          대기 중인 작업이 없으면 true
//     jobs.clock()          현재 시각 (0 부터 시작)
//
//   실행 예:
//     add A(5) -> front=A, back=A, size=1
//     add B(2) -> front=A, back=B, size=2
//     run -> A done at t=5 (size=1)
//     add C(3) -> front=B, back=C, size=2
//     run -> B done at t=7 (size=1)
// ════════════════════════════════════════════════════════════════
struct Job {
    string name;
    int    time;
};

// TODO: JobQueue<Container>


// ── runner (수정하지 마세요) ───────────────────────────────────
struct Command {
    string op;
    string arg;
};

struct JobCommand {
    string op;
    Job    job;
};

template<typename Container>
void runEditor(const vector<Command>& cmds, bool verbose) {
    TextEditor<Container> editor;
    for (const auto& c : cmds) {
        bool ok = true;
        if (c.op == "type")      editor.type(c.arg);
        else if (c.op == "undo") ok = editor.undo();
        else if (c.op == "redo") ok = editor.redo();
        if (!verbose) continue;

        cout << c.op << (c.op == "type" ? " " + c.arg : "") << " -> ";
        if (!ok) cout << "nothing to " << c.op << "\n";
        else     cout << "\"" << editor.text() << "\" (undo=" << editor.undoCount()
                      << ", redo=" << editor.redoCount() << ")" << "\n";
    }
    if (!verbose)
        cout << "final: \"" << editor.text() << "\" (undo=" << editor.undoCount()
             << ", redo=" << editor.redoCount() << ")" << "\n";
}

template<typename Container>
void runJobs(const vector<JobCommand>& cmds, bool verbose) {
    JobQueue<Container> jobs;
    vector<string> done;
    for (const auto& c : cmds) {
        if (c.op == "add") {
            jobs.add(c.job);
            if (verbose)
                cout << "add " << c.job.name << "(" << c.job.time << ") -> front=" << jobs.front().name
                     << ", back=" << jobs.back().name << ", size=" << jobs.size() << "\n";
        } else if (jobs.empty()) {
            if (verbose) cout << "run -> nothing to run" << "\n";
        } else {
            Job finished = jobs.runNext();
            done.push_back(finished.name);
            if (verbose)
                cout << "run -> " << finished.name << " done at t=" << jobs.clock()
                     << " (size=" << jobs.size() << ")" << "\n";
        }
    }
    if (!verbose) {
        cout << "final: done =";
        if (done.empty()) cout << " (none)";
        for (const auto& name : done) cout << " " << name;
        cout << ", t=" << jobs.clock() << ", waiting=" << jobs.size() << "\n";
    }
}

void runProblem3(istream& in) {
    cout << "=== Problem 3: STL Container Adapters ===" << "\n";

    int m;
    in >> m;
    vector<Command> cmds(m);
    for (auto& c : cmds) {
        in >> c.op;
        if (c.op == "type") in >> c.arg;
    }

    // [Part 1] 같은 TextEditor, 다른 Underlying Container
    cout << "[stack<string> (deque)]" << "\n";
    runEditor<deque<string>>(cmds, true);
    cout << "[stack<string, vector<string>>]" << "\n";
    runEditor<vector<string>>(cmds, false);
    cout << "[stack<string, list<string>>]" << "\n";
    runEditor<list<string>>(cmds, false);

    // [Part 2] 같은 JobQueue, 다른 Underlying Container
    int k;
    in >> k;
    vector<JobCommand> jobCmds(k);
    for (auto& c : jobCmds) {
        in >> c.op;
        if (c.op == "add") in >> c.job.name >> c.job.time;
    }

    cout << "[queue<Job> (deque)]" << "\n";
    runJobs<deque<Job>>(jobCmds, true);
    cout << "[queue<Job, list<Job>>]" << "\n";
    runJobs<list<Job>>(jobCmds, false);
}
// ─────────────────────────────────────────────────────────────
