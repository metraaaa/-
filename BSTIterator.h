#pragma once
#include "TreeNode.h"

template <typename T>
class BSTIterator {
private:
    TreeNode<T>* current;
    TreeNode<T>* rootRef; // нужен для перехода к максимуму при --end()

    TreeNode<T>* findMin(TreeNode<T>* node) const;
    TreeNode<T>* findMax(TreeNode<T>* node) const;

public:
    BSTIterator(TreeNode<T>* curr = nullptr, TreeNode<T>* root = nullptr)
        : current(curr), rootRef(root) {
    }

    ~BSTIterator() = default;

    T& operator*();
    T* operator->();

    BSTIterator<T>& operator++();    // префиксный ++
    BSTIterator<T> operator++(int);  // постфиксный ++
    BSTIterator<T>& operator--();    // префиксный --
    BSTIterator<T> operator--(int);  // постфиксный --

    bool operator==(const BSTIterator<T>& other) const;
    bool operator!=(const BSTIterator<T>& other) const;
};
