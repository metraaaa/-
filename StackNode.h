#pragma once

template <typename T>
class CustomStack;

template <typename T>
class StackNode {
private:
    T data;
    StackNode<T>* next;

    friend class CustomStack<T>;

public:
    StackNode(const T& val, StackNode<T>* nxt = nullptr) : data(val), next(nxt) {}
    ~StackNode() = default;
};
