/*
 * Problem 4: Iterator Pattern — SimpleVector
 * 학번:
 * 이름:
 *
 * 컴파일: g++ -std=c++17 -o problem4 problem4.cpp
 * 참고: 아래 TODO 를 모두 구현해야 컴파일됩니다.
 */
#include <iostream>
#include <string>
#include <list>
using namespace std;

// ── Iterator Interface (수정하지 마세요) ────────────────────────
// 모든 Concrete Iterator 가 구현해야 하는 공통 Interface 입니다.
//   hasNext() : 아직 방문하지 않은 원소가 남아 있으면 true
//   next()    : 현재 위치의 원소를 반환하고, 다음 위치로 이동
//               (Client 는 hasNext() 가 true 일 때만 next() 를 호출합니다.)
template<typename T>
class Iterator {
public:
    virtual bool hasNext() const = 0;
    virtual T next() = 0;
    virtual ~Iterator() = default;
};

// ── Client 함수 (수정하지 마세요) ───────────────────────────────
// Iterator<T> Interface 만 사용합니다.
// 어떤 Container 를 순회하는지, 내부가 배열인지 list 인지 알지 못합니다.
template<typename T>
void printAll(const string& label, Iterator<T>* it) {
    cout << label << ":";
    if (!it->hasNext()) cout << " (empty)";
    while (it->hasNext()) cout << " " << it->next();
    cout << "\n";
}

template<typename T>
T sumAll(Iterator<T>* it) {
    T sum{};
    while (it->hasNext()) sum += it->next();
    return sum;
}

template<typename T> class SimpleVectorIterator;


// ════════════════════════════════════════════════════════════════
//   SimpleVector<T> — 지난주에 구현한 동적 배열
//
//   이미 구현된 Member Function 은 수정하지 마세요.
//   이번 문제에서는 Iterator 가 내부 배열을 직접 다루지 않도록
//   begin() / end() (raw pointer 반환) 를 제거했습니다.
//
//   TODO:
//     Iterator<T>* createIterator() const 를 추가하세요.
//       → new 로 SimpleVectorIterator<T> 를 생성하여 Iterator<T>* 로 반환
//       → 반환된 Iterator 는 호출한 쪽(Client) 에서 delete 합니다.
// ════════════════════════════════════════════════════════════════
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
        if (size_ > 0) --size_;
    }

    T& operator[](size_t i)             { return data_[i]; }
    const T& operator[](size_t i) const { return data_[i]; }

    size_t size()  const { return size_; }
    bool   empty() const { return size_ == 0; }

    // TODO: createIterator() 추가
};


// ════════════════════════════════════════════════════════════════
//   SimpleVectorIterator<T> — SimpleVector 를 앞에서부터 순회
//
//   요구 사항:
//     - Iterator<T> 를 상속받아 hasNext() / next() 를 Overriding 하세요.
//     - 순회 대상 SimpleVector 와 "현재 순회 위치" 를 Member 로 관리하세요.
//       (위치 정보는 Container 가 아닌 Iterator 가 가지고 있어야 합니다.)
//     - 원소 접근은 SimpleVector 의 public Interface
//       (operator[], size()) 만 사용하세요. data_ 에 직접 접근하지 마세요.
// ════════════════════════════════════════════════════════════════
template<typename T>
class SimpleVectorIterator /* TODO */ {
    // TODO
};


// ════════════════════════════════════════════════════════════════
//   ListIterator<T> / ListCollection<T> — std::list 기반 Container
//
//   ListIterator<T>
//     - Iterator<T> 를 상속받아 std::list<T> 를 순회하세요.
//     - 내부적으로 std::list<T>::const_iterator 를 사용하여
//       현재 위치와 끝 위치를 관리하세요.
//         (typename list<T>::const_iterator cur_;)
//
//   ListCollection<T>
//     - std::list<T> 를 Member 로 가집니다.
//     - void add(const T& value)               : 맨 뒤에 원소 추가
//     - Iterator<T>* createIterator() const    : ListIterator<T> 를 생성하여 반환
// ════════════════════════════════════════════════════════════════
template<typename T>
class ListIterator /* TODO */ {
    // TODO
};

template<typename T>
class ListCollection /* TODO */ {
    // TODO
};


// ── runner (수정하지 마세요) ───────────────────────────────────
int main() {
    cout << "=== Problem 4: Iterator Pattern ===" << "\n";

    SimpleVector<int> vec;
    for (int v : {10, 20, 30}) vec.push_back(v);

    cout << "[SimpleVectorIterator]" << "\n";
    Iterator<int>* it = vec.createIterator();
    while (it->hasNext())
        cout << it->next() << "\n";
    delete it;

    vec.push_back(40);
    Iterator<int>* all = vec.createIterator();
    printAll("vec", all);
    delete all;

    cout << "[Independent iterators]" << "\n";
    Iterator<int>* it1 = vec.createIterator();
    Iterator<int>* it2 = vec.createIterator();
    cout << "it1 -> " << it1->next() << "\n";
    cout << "it1 -> " << it1->next() << "\n";
    cout << "it2 -> " << it2->next() << "\n";
    cout << "it1 -> " << it1->next() << "\n";
    cout << "it2 -> " << it2->next() << "\n";
    cout << "it1 -> " << it1->next() << "\n";
    cout << "it1.hasNext = " << it1->hasNext()
         << ", it2.hasNext = " << it2->hasNext() << "\n";
    delete it1;
    delete it2;

    cout << "[ListCollection<string>]" << "\n";
    ListCollection<string> names;
    names.add("Alice");
    names.add("Bob");
    names.add("Charlie");
    Iterator<string>* nit = names.createIterator();
    printAll("names", nit);
    delete nit;

    cout << "[Same interface, different containers]" << "\n";
    SimpleVector<string>   sv;
    ListCollection<string> lc;
    for (const char* c : {"red", "green", "blue"}) {
        sv.push_back(c);
        lc.add(c);
    }
    Iterator<string>* its[] = { sv.createIterator(), lc.createIterator() };
    const char* labels[] = { "SimpleVector<string>", "ListCollection<string>" };
    for (int i = 0; i < 2; i++) {
        printAll(labels[i], its[i]);
        delete its[i];
    }

    ListCollection<int> nums;
    for (int v : {10, 20, 30, 40}) nums.add(v);
    Iterator<int>* s1 = vec.createIterator();
    Iterator<int>* s2 = nums.createIterator();
    cout << "sum(SimpleVector<int>)   = " << sumAll(s1) << "\n";
    cout << "sum(ListCollection<int>) = " << sumAll(s2) << "\n";
    delete s1;
    delete s2;

    cout << "[Empty container]" << "\n";
    SimpleVector<double>   emptyVec;
    ListCollection<double> emptyList;
    Iterator<double>* e1 = emptyVec.createIterator();
    Iterator<double>* e2 = emptyList.createIterator();
    printAll("SimpleVector<double>", e1);
    printAll("ListCollection<double>", e2);
    delete e1;
    delete e2;

    return 0;
}
// ─────────────────────────────────────────────────────────────
