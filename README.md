## 개요

**Functor (Function Object)**, **STL Functors**, **STL Container Adapters**, 그리고
**Iterator Pattern** 과 **Adapter Pattern** 을 실습합니다.  
총 5문제로 구성되어 있으며, 각 `problem*.cpp` 파일의 TODO 를 구현하세요.  
`main.cpp` 와 각 파일의 `runner (수정하지 마세요)` 영역은 수정하지 않습니다.

- **Problem 1 ~ 3**: `main.cpp` + `problem{n}.cpp` 를 문제별로 따로 컴파일하여 자동 채점됩니다.
  (한 문제가 컴파일되지 않아도 나머지 문제는 채점됩니다.)
- **Problem 4 ~ 5**: 각 파일을 단독으로 컴파일하며, 고정 출력과 비교하여 채점됩니다.
- 모든 문제에서 구현할 Class 의 선언은 제공되지 않으므로, 구현하기 전에는 컴파일되지 않습니다.

---

## 개발 환경 준비

g++ 컴파일러가 필요합니다. 이미 설치되어 있다면 다음 단계로 넘어가세요.

| 운영체제 | 설치 방법 |
|---|---|
| Windows | [MSYS2](https://www.msys2.org/) 설치 후 `pacman -S mingw-w64-ucrt-x86_64-gcc` |
| macOS | 터미널에서 `xcode-select --install` |
| Linux (Ubuntu) | `sudo apt install build-essential` |

설치 확인:
```bash
g++ --version
```

---

## 파일 구조

```
homework12/
├── main.cpp              ← 수정 금지. Problem 1~3 테스트 실행 로직 (-DPROBLEM=n 으로 문제 선택).
├── problem1.cpp          ← Problem 1 구현 (Functor)
├── problem2.cpp          ← Problem 2 구현 (STL Functors)
├── problem3.cpp          ← Problem 3 구현 (STL Container Adapters)
├── problem4.cpp          ← Problem 4 구현 (Iterator Pattern) — 단독 컴파일
├── problem5.cpp          ← Problem 5 구현 (Adapter Pattern) — 단독 컴파일
├── test12.sh             ← 채점 스크립트 (macOS / Linux)
├── test12.bat            ← 채점 스크립트 (Windows)
└── Test/
    ├── case1.txt         ← 테스트 케이스 1 입력 ([Problem n] 구역별 입력)
    ├── case2.txt         ← 테스트 케이스 2 입력
    ├── case3.txt         ← 테스트 케이스 3 입력
    ├── expected1.txt     ← 테스트 케이스 1 기대 출력
    ├── expected2.txt     ← 테스트 케이스 2 기대 출력
    ├── expected3.txt     ← 테스트 케이스 3 기대 출력
    ├── expected4.txt     ← Problem 4 기대 출력
    └── expected5.txt     ← Problem 5 기대 출력
```

---

## 문제 1 — Functor (`problem1.cpp`)

**컴파일 및 실행**

```bash
g++ -std=c++17 -DPROBLEM=1 main.cpp problem1.cpp -o p1
./p1 Test/case1.txt
```

**Class 선언은 제공되지 않습니다.** runner 코드와 제공 Algorithm(`applyEach`, `countIf`)이
**수정 없이 컴파일되고 기대 출력이 나오도록** Functor 를 직접 설계하세요.
Member Variable, Constructor, `operator()` 의 Parameter / Return Type, Class Template 여부를
모두 직접 결정해야 합니다.

**설계할 Functor**

| Functor | 사용 예 | 확인하는 개념 |
|---|---|---|
| `Multiplier` / `Adder` | `Multiplier twice(2); twice(7)` → 14 | 같은 Class, 서로 다른 상태 |
| `Accumulator` | `acc(4); acc(-2);` → 4, 2 / `total()`, `count()` | 호출 사이에 유지되는 상태 |
| `CloserTo` | `sort(v.begin(), v.end(), CloserTo(4))` | 상태(기준값)를 가진 비교 Functor |
| `InRange<T>` | `countIf(words, InRange<string>("b", "h"))` | Class Template Functor |

**활용 개념**
- Function Pointer vs. Function Object — 같은 Algorithm 에 `square` 와 Functor 를 전달
- Function Call Operator (`operator()`)
- Functor 를 Function Argument 로 전달, Functor 의 내부 상태 관리
- Class Template 과 Functor

**기대 출력 — case1 기준**

```
=== Problem 1: Functor ===
[Multiplier / Adder]
twice(7) = 14
timesK(7) = 21
plus10(7) = 17
[applyEach]
square: 16 4 49 1 100
timesK: 12 -6 21 3 30
minus1: 3 -3 6 0 9
[Accumulator]
running: 4 2 9 10 20
total = 20, count = 5
[CloserTo]
closer to 4: 4 1 7 -2 10
[InRange<T>]
data in [0, 5] = 2
normal temps = 3
words in [b, h] = 3
```

---

## 문제 2 — STL Functors (`problem2.cpp`)

**컴파일 및 실행**

```bash
g++ -std=c++17 -DPROBLEM=2 main.cpp problem2.cpp -o p2
./p2 Test/case1.txt
```

**정렬 알고리즘(`printSorted`)은 하나로 고정되어 있고, 전달하는 Functor 만 바꿔서 동작을 변경**합니다.
Class 선언은 제공되지 않으며, runner 가 수정 없이 컴파일되도록 직접 설계합니다.

**[Part A] 사용자 정의 Functor 설계**

| Functor | 사용 예 | 설명 |
|---|---|---|
| `ByName` / `ById` | `printSorted(students, ByName{})` | 이름 / 학번 오름차순 |
| `ByScore` | `printSorted(students, ByScore{})` | 성적 내림차순, 같은 성적이면 학번 오름차순 |
| `AtLeast` | `transform(..., AtLeast(60))` | 기준 점수를 기억하는 Functor |

**[Part B] 알맞은 STL Functor Object 선언** — `plus<int> add;` 와 같은 형태로 완성

| Object | 전달되는 곳 | 역할 |
|---|---|---|
| `scoreOrder` | `sort` | int 내림차순 |
| `addScores` | `transform` (두 범위) | int 두 개를 더함 |
| `bothTrue` | `transform` (두 범위) | bool 두 개가 모두 true |
| `flip` | `transform` (한 범위) | bool 반전 |

**활용 개념**
- Arithmetic / Comparison / Logical Functors (`<functional>`)
- 사용자 정의 Comparison Functor
- `std::sort()`, `std::transform()`

**기대 출력 — case1 기준**

```
=== Problem 2: STL Functors ===
[Sort by name]
Alice 20240003 92
Bob 20240001 85
Charlie 20240004 85
David 20240002 52
[Sort by id]
Bob 20240001 85
David 20240002 52
Alice 20240003 92
Charlie 20240004 85
[Sort by score]
Alice 20240003 92
Bob 20240001 85
Charlie 20240004 85
David 20240002 52
[less<int> / scoreOrder]
less<int> : 52 85 85 92
scoreOrder: 92 85 85 52
[addScores]
bonus +5: 90 97 90 57
[AtLeast / bothTrue / flip]
passed   : 1 1 1 0
submitted: 1 1 0 1
eligible : 1 1 0 0
retake   : Bob David
```

---

## 문제 3 — STL Container Adapters (`problem3.cpp`)

**Container Adapter 가 기존 Container 위에 제한된 Interface 를 제공**한다는 점을 확인합니다.

**컴파일 및 실행**

```bash
g++ -std=c++17 -DPROBLEM=3 main.cpp problem3.cpp -o p3
./p3 Test/case1.txt
```

**구현할 항목** (Class 선언은 제공되지 않습니다)

| 항목 | 사용하는 Adapter | 설명 |
|---|---|---|
| `TextEditor<Container>` | `stack<string, Container>` | `type` / `undo` / `redo` 편집기 (LIFO) |
| `JobQueue<Container>` | `queue<Job, Container>` | 도착 순서대로 처리하는 작업 대기열 (FIFO) |

- runner 는 같은 명령을 `deque` / `vector` / `list` 기반 `stack`, `deque` / `list` 기반 `queue` 로 실행합니다.
  **Underlying Container 가 달라도 결과는 같아야 합니다.**

**활용 개념**
- `std::stack` (LIFO): `push`, `pop`, `top`, `empty`, `size`
- `std::queue` (FIFO): `push`, `pop`, `front`, `back`, `empty`, `size`
- Underlying Container 지정: `stack<T, vector<T>>`, `stack<T, list<T>>`, `queue<T, list<T>>`

**기대 출력 — case1 기준**

```
=== Problem 3: STL Container Adapters ===
[stack<string> (deque)]
type Hello -> "Hello" (undo=1, redo=0)
type World -> "Hello World" (undo=2, redo=0)
undo -> "Hello" (undo=1, redo=1)
type C++ -> "Hello C++" (undo=2, redo=0)
undo -> "Hello" (undo=1, redo=1)
redo -> "Hello C++" (undo=2, redo=0)
redo -> nothing to redo
[stack<string, vector<string>>]
final: "Hello C++" (undo=2, redo=0)
[stack<string, list<string>>]
final: "Hello C++" (undo=2, redo=0)
[queue<Job> (deque)]
add A(5) -> front=A, back=A, size=1
add B(2) -> front=A, back=B, size=2
run -> A done at t=5 (size=1)
add C(3) -> front=B, back=C, size=2
run -> B done at t=7 (size=1)
run -> C done at t=10 (size=0)
run -> nothing to run
[queue<Job, list<Job>>]
final: done = A B C, t=10, waiting=0
```

---

## 문제 4 — Iterator Pattern: SimpleVector (`problem4.cpp`)

**컴파일 및 실행**

```bash
g++ -std=c++17 -o problem4 problem4.cpp
./problem4
```

지난주에 구현한 `SimpleVector<T>` 에 **Interface 기반 Iterator Pattern** 을 적용하세요.

**클래스 구성**

| Class | 역할 |
|---|---|
| `Iterator<T>` (제공) | 공통 Iterator Interface — `hasNext()`, `next()` |
| `SimpleVector<T>` | `createIterator()` 추가 |
| `SimpleVectorIterator<T>` | SimpleVector 를 순회하는 Concrete Iterator |
| `ListIterator<T>` / `ListCollection<T>` | `std::list` 기반 Container 와 Iterator |
| `printAll` / `sumAll` (제공) | `Iterator<T>` Interface 만 사용하는 Client 함수 |

**확인 사항**
- Iterator 가 현재 순회 위치를 직접 관리하는가?
- Container 의 내부 배열(`data_`) 을 외부에 노출하지 않는가?
- 여러 Iterator 가 서로 독립적으로 순회하는가?
- 같은 Interface 로 서로 다른 Container 를 순회할 수 있는가?

**기대 출력**

```
=== Problem 4: Iterator Pattern ===
[SimpleVectorIterator]
10
20
30
vec: 10 20 30 40
[Independent iterators]
it1 -> 10
it1 -> 20
it2 -> 10
it1 -> 30
it2 -> 20
it1 -> 40
it1.hasNext = 0, it2.hasNext = 1
[ListCollection<string>]
names: Alice Bob Charlie
[Same interface, different containers]
SimpleVector<string>: red green blue
ListCollection<string>: red green blue
sum(SimpleVector<int>)   = 100
sum(ListCollection<int>) = 100
[Empty container]
SimpleVector<double>: (empty)
ListCollection<double>: (empty)
```

---

## 문제 5 — Adapter Pattern: SimpleStack (`problem5.cpp`)

**컴파일 및 실행**

```bash
g++ -std=c++17 -o problem5 problem5.cpp
./problem5
```

`SimpleVector<T>` 를 **수정하지 않고**, Stack Interface 를 제공하는 **Adapter Class** 를 구현하세요.

**클래스 구성** (괄호 안은 강의 자료의 Duck / Turkey 예제)

| Class | 역할 |
|---|---|
| `Stack<T>` (제공) | Target Interface (`Duck`) |
| `ArrayStack<T>` (제공) | Stack Interface 를 직접 구현한 Class (`MallardDuck`) |
| `SimpleVector<T>` (제공, 수정 금지) | Adaptee (`WildTurkey`) |
| `StackAdapter<T>` | `Stack<T>` 상속 + `SimpleVector<T>` Member (`TurkeyAdapter`) |
| `isBalanced` / `transfer` (제공) | `Stack<T>` Interface 에만 의존하는 Client 함수 (`testDuck`) |

| Stack Interface | SimpleVector 의 기능 |
|---|---|
| `push()` | `push_back()` |
| `pop()` | `pop_back()` |
| `top()` | `operator[]` 와 `size()` |
| `size()` | `size()` |
| `empty()` | `empty()` |

**활용 개념**
- Target / Adapter / Adaptee
- Interface Inheritance, Composition (HAS-A), Delegation
- Dependency Inversion Principle — Client 는 구체 Class 가 아닌 Interface 에 의존

**기대 출력**

```
=== Problem 5: Adapter Pattern ===
[StackAdapter<int>]
push 10, 20, 30
top = 30, size = 3
after pop: top = 20, size = 2
empty = 0
[StackAdapter<string>]
pop order: c b a
[Client: isBalanced with ArrayStack<char>]
(a+b)*[c-d] -> balanced
{[(])} -> not balanced
((a+b) -> not balanced
a+b) -> not balanced
{x[y(z)]} -> balanced
[Client: isBalanced with StackAdapter<char>]
(a+b)*[c-d] -> balanced
{[(])} -> not balanced
((a+b) -> not balanced
a+b) -> not balanced
{x[y(z)]} -> balanced
[transfer: ArrayStack -> StackAdapter]
src top = 3, size = 3
src empty = 1, dst size = 3
dst pop order: 1 2 3
```

---

## 테스트 방법

```bash
# macOS / Linux
bash test12.sh
```

```bat
rem Windows
test12.bat
```

문제별로 `PASS` / `FAIL` 을 출력합니다.

| 문제 | 채점 방식 |
|---|---|
| Problem 1 ~ 3 | `main.cpp + problem{n}.cpp` 컴파일, 테스트 케이스 3개 비교 |
| Problem 4 ~ 5 | 각 `problem{n}.cpp` 단독 컴파일, 고정 출력 비교 |

- `test12.sh` 와 GitHub Actions 는 Problem 1 ~ 3 을 문제별로 따로 컴파일하므로, 한 문제의 컴파일 에러가 다른 문제의 채점에 영향을 주지 않습니다.
- `test12.bat` 은 `problem1~3.cpp` 를 함께 컴파일하므로, 한 문제라도 컴파일되지 않으면 세 문제 모두 `FAIL` 로 표시됩니다.

---

## 제출 방법 (git)

```bash
git add problem1.cpp problem2.cpp problem3.cpp problem4.cpp problem5.cpp
git commit -m "학번 이름"
git push
```

- push 후 저장소의 **Actions 탭** 에서 자동 채점 결과를 확인할 수 있습니다.
- 마감 전까지 몇 번이든 다시 제출할 수 있습니다.
