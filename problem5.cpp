/*
 * Problem 5: Adapter Pattern — SimpleStack
 * 학번:
 * 이름:
 *
 * 컴파일: g++ -std=c++17 -o problem5 problem5.cpp
 * 참고: 아래 TODO 를 모두 구현해야 컴파일됩니다.
 */
#include <iostream>
#include <string>
using namespace std;

// ── Target Interface (수정하지 마세요) ──────────────────────────
// Client 가 사용하는 Stack Interface 입니다.
// Client 코드(isBalanced, transfer, runner) 는 이 Interface 에만 의존합니다.
// (강의 자료의 Duck Interface 에 해당)
// pop() / top() 은 Stack 이 비어 있지 않을 때만 호출됩니다.
template<typename T>
class Stack {
public:
    virtual void push(const T& value) = 0;
    virtual void pop() = 0;
    virtual const T& top() const = 0;
    virtual size_t size() const = 0;
    virtual bool empty() const = 0;
    virtual ~Stack() = default;
};


// ── Client 코드 (수정하지 마세요) ───────────────────────────────
// Stack<T> Interface 에만 의존하는 함수들입니다.
// 어떤 Class 가 Stack 을 구현했는지 전혀 모르는 상태로 작성되어 있습니다.
// (강의 자료의 testDuck(Duck* duck) 에 해당)

// 괄호 ( ) [ ] { } 가 올바르게 짝지어져 있는지 검사
bool isBalanced(const string& expr, Stack<char>& st) {
    while (!st.empty()) st.pop();

    for (char c : expr) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (st.empty()) return false;
            char open = st.top();
            st.pop();
            if ((c == ')' && open != '(') ||
                (c == ']' && open != '[') ||
                (c == '}' && open != '{'))
                return false;
        }
    }
    return st.empty();
}

// from 의 원소를 모두 꺼내 to 에 옮겨 담음
template<typename T>
void transfer(Stack<T>& from, Stack<T>& to) {
    while (!from.empty()) {
        to.push(from.top());
        from.pop();
    }
}


// ── Stack Interface 를 직접 구현한 Class (수정하지 마세요) ──────────
// 처음부터 Stack<T> Interface 에 맞춰 작성된 Class 입니다.
// (강의 자료의 MallardDuck 에 해당)
template<typename T>
class ArrayStack : public Stack<T> {
    T      data_[100];
    size_t size_;
public:
    ArrayStack() : size_(0) {}
    void push(const T& value) override { data_[size_++] = value; }
    void pop() override                { --size_; }
    const T& top() const override      { return data_[size_ - 1]; }
    size_t size() const override       { return size_; }
    bool empty() const override        { return size_ == 0; }
};


// ── Adaptee (수정하지 마세요) ───────────────────────────────────
// 지난주에 구현한 SimpleVector 입니다. (강의 자료의 WildTurkey 에 해당)
// 이 Class 에 push() / top() 같은 Stack 함수를 "추가하지 않고"
// Adapter 를 통해 Stack Interface 를 제공하는 것이 이번 문제의 목표입니다.
template<typename T>
class SimpleVector {
    T*     data_;
    size_t size_;
    size_t cap_;

    void grow() {
        size_t newCap = (cap_ == 0) ? 1 : cap_ * 2;
        T* newData = new T[newCap];
        for (size_t i = 0; i < size_; i++)
            newData[i] = data_[i];
        delete[] data_;
        data_ = newData;
        cap_  = newCap;
    }

public:
    SimpleVector() : data_(nullptr), size_(0), cap_(0) {}

    SimpleVector(const SimpleVector& other)
        : data_(nullptr), size_(0), cap_(0)
    {
        for (size_t i = 0; i < other.size_; i++)
            push_back(other.data_[i]);
    }

    SimpleVector& operator=(const SimpleVector& other) {
        if (this == &other) return *this;
        delete[] data_;
        data_ = nullptr; size_ = 0; cap_ = 0;
        for (size_t i = 0; i < other.size_; i++)
            push_back(other.data_[i]);
        return *this;
    }

    ~SimpleVector() { delete[] data_; }

    void push_back(const T& val) {
        if (size_ == cap_) grow();
        data_[size_++] = val;
    }

    void pop_back() {
        if (size_ > 0) --size_;    // 비어 있으면 조용히 무시
    }

    T& operator[](size_t i)             { return data_[i]; }
    const T& operator[](size_t i) const { return data_[i]; }

    size_t size()  const { return size_; }
    bool   empty() const { return size_ == 0; }

    T*       begin()       { return data_; }
    const T* begin() const { return data_; }
    T*       end()         { return data_ + size_; }
    const T* end()   const { return data_ + size_; }
};


// ════════════════════════════════════════════════════════════════
//   StackAdapter<T> 를 구현하세요. (Adapter)
//
//   Stack<T> Interface 의 함수 호출을 SimpleVector<T> 의 함수 호출로
//   변환(Delegation) 하는 Adapter 입니다. (강의 자료의 TurkeyAdapter 에 해당)
//
//   요구 사항:
//     - Stack<T> 를 상속받아 모든 Pure Virtual Function 을 Overriding 하세요.
//     - SimpleVector<T> 를 Member Object 로 가지세요. (Composition, HAS-A)
//     - 각 함수는 아래 표와 같이 SimpleVector 에 위임하세요.
//
//         Stack Interface  |  SimpleVector 의 기능
//         -----------------+-------------------------
//         push()           |  push_back()
//         pop()            |  pop_back()
//         top()            |  operator[] 와 size()
//         size()           |  size()
//         empty()          |  empty()
//
//     - SimpleVector 의 코드는 수정하지 마세요.
//       SimpleVector 에 push() / top() 을 추가하는 것이 아니라,
//       Adapter 가 Stack 의 호출을 SimpleVector 의 호출로 바꿔 주어야 합니다.
// ════════════════════════════════════════════════════════════════
template<typename T>
class StackAdapter /* TODO */ {
    // TODO
};


// ── runner (수정하지 마세요) ───────────────────────────────────
template<typename T>
void drainAndPrint(const string& label, Stack<T>& st) {
    cout << label << ":";
    while (!st.empty()) {
        cout << " " << st.top();
        st.pop();
    }
    cout << "\n";
}

void checkExpressions(Stack<char>& st) {
    const string exprs[] = { "(a+b)*[c-d]", "{[(])}", "((a+b)", "a+b)", "{x[y(z)]}" };
    for (const auto& e : exprs)
        cout << e << " -> " << (isBalanced(e, st) ? "balanced" : "not balanced") << "\n";
}

int main() {
    cout << "=== Problem 5: Adapter Pattern ===" << "\n";

    cout << "[StackAdapter<int>]" << "\n";
    StackAdapter<int> adapter;
    Stack<int>* stack = &adapter;
    stack->push(10);
    stack->push(20);
    stack->push(30);
    cout << "push 10, 20, 30" << "\n";
    cout << "top = " << stack->top() << ", size = " << stack->size() << "\n";
    stack->pop();
    cout << "after pop: top = " << stack->top() << ", size = " << stack->size() << "\n";
    cout << "empty = " << stack->empty() << "\n";

    cout << "[StackAdapter<string>]" << "\n";
    StackAdapter<string> words;
    for (const char* w : {"a", "b", "c"}) words.push(w);
    drainAndPrint("pop order", words);

    cout << "[Client: isBalanced with ArrayStack<char>]" << "\n";
    ArrayStack<char> arrayCharStack;
    checkExpressions(arrayCharStack);

    cout << "[Client: isBalanced with StackAdapter<char>]" << "\n";
    StackAdapter<char> charStack;
    checkExpressions(charStack);

    cout << "[transfer: ArrayStack -> StackAdapter]" << "\n";
    ArrayStack<int>   src;
    StackAdapter<int> dst;
    for (int v : {1, 2, 3}) src.push(v);
    cout << "src top = " << src.top() << ", size = " << src.size() << "\n";
    transfer<int>(src, dst);
    cout << "src empty = " << src.empty() << ", dst size = " << dst.size() << "\n";
    drainAndPrint("dst pop order", dst);

    return 0;
}
// ─────────────────────────────────────────────────────────────
