#pragma once
#include <cstddef>
#include "StackNode.h"

template <typename T>
class CustomStack {
private:
    StackNode<T>* topNode;
    std::size_t count;

    void copyFrom(const CustomStack<T>& other);

public:
    CustomStack() : topNode(nullptr), count(0) {}

    CustomStack(const CustomStack<T>& other) : topNode(nullptr), count(0) {
        copyFrom(other);
    }

    ~CustomStack() { clear(); }

    CustomStack<T>& operator=(const CustomStack<T>& other);

    void push(const T& value);
    void pop();
    T& top();
    const T& top() const;
    bool empty() const;
    std::size_t size() const;
    void clear();
};
