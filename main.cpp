#include <iostream>
#include <stdexcept>
#include <cassert>

using namespace std;

const int MAX_SIZE = 100;

template <typename T>
class MyQueue {
private:
    T arr[MAX_SIZE];
    int front;
    int back;
    int count;

public:
    MyQueue() : front(0), back(0), count(0) {}

    bool is_empty() const {
        return count == 0;
    }

    bool is_full() const {
        return count == MAX_SIZE;
    }

    void push(const T& element) {
        if (is_full()) {
            throw overflow_error("Queue is full");
        }
        arr[back] = element;
        back = (back + 1) % MAX_SIZE;
        count++;
    }

    T pop() {
        if (is_empty()) {
            throw underflow_error("Queue is empty");
        }
        T value = arr[front];
        front = (front + 1) % MAX_SIZE;
        count--;
        return value;
    }

    T peek() const {
        if (is_empty()) {
            throw underflow_error("Queue is empty");
        }
        return arr[front];
    }

    int size() const {
        return count;
    }
};

template <typename T>
class MyQuack {
private:
    T arr[MAX_SIZE];
    int front;
    int back;
    int count;

public:
    MyQuack() : front(0), back(0), count(0) {}

    bool is_empty() const {
        return count == 0;
    }

    bool is_full() const {
        return count == MAX_SIZE;
    }

    void push_back(const T& element) {
        if (is_full()) {
            throw overflow_error("Quack is full");
        }
        arr[back] = element;
        back = (back + 1) % MAX_SIZE;
        count++;
    }

    void push_front(const T& element) {
        if (is_full()) {
            throw overflow_error("Quack is full");
        }
        front = (front - 1 + MAX_SIZE) % MAX_SIZE;
        arr[front] = element;
        count++;
    }

    T pop_front() {
        if (is_empty()) {
            throw underflow_error("Quack is empty");
        }
        T value = arr[front];
        front = (front + 1) % MAX_SIZE;
        count--;
        return value;
    }

    T pop_back() {
        if (is_empty()) {
            throw underflow_error("Quack is empty");
        }
        back = (back - 1 + MAX_SIZE) % MAX_SIZE;
        T value = arr[back];
        count--;
        return value;
    }

    T peek_front() const {
        if (is_empty()) {
            throw underflow_error("Quack is empty");
        }
        return arr[front];
    }

    T peek_back() const {
        if (is_empty()) {
            throw underflow_error("Quack is empty");
        }
        int last = (back - 1 + MAX_SIZE) % MAX_SIZE;
        return arr[last];
    }

    int size() const {
        return count;
    }
};

int main() {
    MyQueue<int> a;
    assert(a.is_empty());
    assert(a.size() == 0);
    a.push(1);
    a.push(2);
    a.push(3);
    assert(!a.is_empty());
    assert(a.size() == 3);
    assert(a.peek() == 1);
    assert(a.pop() == 1);
    assert(a.pop() == 2);
    assert(a.pop() == 3);
    assert(a.is_empty());
    assert(a.size() == 0);
    
    for (int i = 0; i < MAX_SIZE; i++) {
        a.push(i);
    }
    assert(a.is_full());
    assert(a.size() == MAX_SIZE);

    MyQuack<int> b;

    assert(b.is_empty());
    assert(b.size() == 0);

    b.push_back(10);
    b.push_front(20);
    b.push_back(30);

    assert(b.size() == 3);
    assert(b.peek_front() == 20);
    assert(b.peek_back() == 30);
    int pf = b.pop_front();
    assert(pf == 20);
    assert(b.size() == 2);
    assert(b.peek_front() == 10);
    int pb = b.pop_back();  
    assert(pb == 30);
    assert(b.size() == 1);
    assert(b.peek_back() == 10);
    assert(b.pop_front() == 10);
    assert(b.is_empty());

    
    for (int i = 0; i < MAX_SIZE; i++) {
        b.push_back(i);
    }
    assert(b.is_full());

    cout << "All tests passed!\n";
    return 0;
}