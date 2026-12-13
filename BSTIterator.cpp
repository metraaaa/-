#include "BSTIterator.h"
#include "ContainerException.h"
#include "Citizen.h"
#include "Violation.h"

template <typename T>
TreeNode<T>* BSTIterator<T>::findMin(TreeNode<T>* node) const {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

template <typename T>
TreeNode<T>* BSTIterator<T>::findMax(TreeNode<T>* node) const {
    while (node != nullptr && node->right != nullptr) {
        node = node->right;
    }
    return node;
}

template <typename T>
T& BSTIterator<T>::operator*() {
    if (current == nullptr) {
        throw ContainerException(203, "BSTIterator", "Разыменование конечного итератора дерева.");
    }
    return current->data;
}

template <typename T>
T* BSTIterator<T>::operator->() {
    return &(**this);
}

template <typename T>
BSTIterator<T>& BSTIterator<T>::operator++() {
    if (current == nullptr) {
        return *this;
    }
    if (current->right != nullptr) {
        current = findMin(current->right);
    }
    else {
        TreeNode<T>* p = current->parent;
        while (p != nullptr && current == p->right) {
            current = p;
            p = p->parent;
        }
        current = p;
    }
    return *this;
}

template <typename T>
BSTIterator<T> BSTIterator<T>::operator++(int) {
    BSTIterator<T> tmp = *this;
    ++(*this);
    return tmp;
}

template <typename T>
BSTIterator<T>& BSTIterator<T>::operator--() {
    if (current == nullptr) {
        current = findMax(rootRef);
        return *this;
    }
    if (current->left != nullptr) {
        current = findMax(current->left);
    }
    else {
        TreeNode<T>* p = current->parent;
        while (p != nullptr && current == p->left) {
            current = p;
            p = p->parent;
        }
        current = p;
    }
    return *this;
}

template <typename T>
BSTIterator<T> BSTIterator<T>::operator--(int) {
    BSTIterator<T> tmp = *this;
    --(*this);
    return tmp;
}

template <typename T>
bool BSTIterator<T>::operator==(const BSTIterator<T>& other) const {
    return current == other.current;
}

template <typename T>
bool BSTIterator<T>::operator!=(const BSTIterator<T>& other) const {
    return current != other.current;
}

// Явное инстанцирование
template class BSTIterator<Citizen>;
template class BSTIterator<Violation*>;
