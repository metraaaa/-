#include "CustomStack.h"
#include "ContainerException.h"
#include "ActionCommand.h"

template <typename T>
void CustomStack<T>::copyFrom(const CustomStack<T>& other) {
    if (other.topNode == nullptr) return;
    StackNode<T>* src = other.topNode;
    topNode = new StackNode<T>(src->data, nullptr);
    StackNode<T>* dst = topNode;
    src = src->next;
    while (src != nullptr) {
        dst->next = new StackNode<T>(src->data, nullptr);
        dst = dst->next;
        src = src->next;
    }
    count = other.count;
}

template <typename T>
CustomStack<T>& CustomStack<T>::operator=(const CustomStack<T>& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

template <typename T>
void CustomStack<T>::push(const T& value) {
    topNode = new StackNode<T>(value, topNode);
    ++count;
}

template <typename T>
void CustomStack<T>::pop() {
    if (empty()) {
        throw ContainerException(201, "CustomStack", "Попытка извлечения из пустого стека.");
    }
    StackNode<T>* temp = topNode;
    topNode = topNode->next;
    delete temp;
    --count;
}

template <typename T>
T& CustomStack<T>::top() {
    if (empty()) {
        throw ContainerException(202, "CustomStack", "Стек пуст, верхний элемент отсутствует.");
    }
    return topNode->data;
}

template <typename T>
const T& CustomStack<T>::top() const {
    if (empty()) {
        throw ContainerException(202, "CustomStack", "Стек пуст, верхний элемент отсутствует.");
    }
    return topNode->data;
}

template <typename T>
bool CustomStack<T>::empty() const {
    return topNode == nullptr;
}

template <typename T>
std::size_t CustomStack<T>::size() const {
    return count;
}

template <typename T>
void CustomStack<T>::clear() {
    while (!empty()) {
        pop();
    }
}

// Явное инстанцирование для используемых в проекте типов
template class CustomStack<ActionCommand>;
