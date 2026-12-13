#pragma once

template <typename T, typename Compare>
class BinarySearchTree;

template <typename T>
class BSTIterator;

template <typename T>
class TreeNode {
private:
    T data;
    TreeNode<T>* left;
    TreeNode<T>* right;
    TreeNode<T>* parent;

    template <typename U, typename C>
    friend class BinarySearchTree;

    friend class BSTIterator<T>;

public:
    explicit TreeNode(const T& val, TreeNode<T>* par = nullptr)
        : data(val), left(nullptr), right(nullptr), parent(par) {
    }

    ~TreeNode() = default;
};
