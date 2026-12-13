#pragma once
#include <functional>
#include <cstddef>
#include <iostream>
#include "TreeNode.h"
#include "BSTIterator.h"

template <typename T, typename Compare = std::less<T>>
class BinarySearchTree {
private:
    TreeNode<T>* root;
    std::size_t count;
    Compare comp;

    TreeNode<T>* insertRec(TreeNode<T>* node, TreeNode<T>* parent, const T& val);
    TreeNode<T>* findMin(TreeNode<T>* node) const;
    TreeNode<T>* removeRec(TreeNode<T>* node, const T& key, bool& removed);
    T* findRec(TreeNode<T>* node, const T& key) const;
    void viewRec(TreeNode<T>* node, std::ostream& os) const;
    void clearRec(TreeNode<T>* node);

    friend class BSTIterator<T>;

public:
    BinarySearchTree() : root(nullptr), count(0) {}
    ~BinarySearchTree() { clear(); }

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    void insert(const T& value);
    void remove(const T& key);
    T* find(const T& key) const;
    void view(std::ostream& os = std::cout) const;

    BSTIterator<T> begin() const;
    BSTIterator<T> end() const;

    std::size_t size() const;
    bool empty() const;
    void clear();
};
