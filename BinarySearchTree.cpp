#include "BinarySearchTree.h"
#include "ContainerException.h"
#include "Citizen.h"
#include "Violation.h"

template <typename T, typename Compare>
TreeNode<T>* BinarySearchTree<T, Compare>::insertRec(TreeNode<T>* node, TreeNode<T>* parent, const T& val) {
    if (node == nullptr) {
        ++count;
        return new TreeNode<T>(val, parent);
    }
    if (comp(val, node->data)) {
        node->left = insertRec(node->left, node, val);
    }
    else if (comp(node->data, val)) {
        node->right = insertRec(node->right, node, val);
    }
    else {
        throw ContainerException(204, "BinarySearchTree", "«апись с таким уникальным ключом уже существует.");
    }
    return node;
}

template <typename T, typename Compare>
TreeNode<T>* BinarySearchTree<T, Compare>::findMin(TreeNode<T>* node) const {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

template <typename T, typename Compare>
TreeNode<T>* BinarySearchTree<T, Compare>::removeRec(TreeNode<T>* node, const T& key, bool& removed) {
    if (node == nullptr) return nullptr;

    if (comp(key, node->data)) {
        node->left = removeRec(node->left, key, removed);
    }
    else if (comp(node->data, key)) {
        node->right = removeRec(node->right, key, removed);
    }
    else {
        removed = true;
        if (node->left == nullptr) {
            TreeNode<T>* temp = node->right;
            if (temp != nullptr) temp->parent = node->parent;
            delete node;
            --count;
            return temp;
        }
        if (node->right == nullptr) {
            TreeNode<T>* temp = node->left;
            if (temp != nullptr) temp->parent = node->parent;
            delete node;
            --count;
            return temp;
        }
        TreeNode<T>* minRight = findMin(node->right);
        node->data = minRight->data;
        bool dummy = false;
        node->right = removeRec(node->right, minRight->data, dummy);
    }
    return node;
}

template <typename T, typename Compare>
T* BinarySearchTree<T, Compare>::findRec(TreeNode<T>* node, const T& key) const {
    if (node == nullptr) return nullptr;
    if (comp(key, node->data)) return findRec(node->left, key);
    if (comp(node->data, key)) return findRec(node->right, key);
    return &(node->data);
}

template <typename T, typename Compare>
void BinarySearchTree<T, Compare>::viewRec(TreeNode<T>* node, std::ostream& os) const {
    if (node != nullptr) {
        viewRec(node->left, os);
        os << node->data << "\n";
        viewRec(node->right, os);
    }
}

template <>
void BinarySearchTree<Violation*, ViolationPtrLess>::viewRec(TreeNode<Violation*>* node, std::ostream& os) const {
    if (node != nullptr) {
        viewRec(node->left, os);
        os << *(node->data) << "\n";
        viewRec(node->right, os);
    }
}

template <typename T, typename Compare>
void BinarySearchTree<T, Compare>::clearRec(TreeNode<T>* node) {
    if (node != nullptr) {
        clearRec(node->left);
        clearRec(node->right);
        delete node;
    }
}

template <typename T, typename Compare>
void BinarySearchTree<T, Compare>::insert(const T& value) {
    root = insertRec(root, nullptr, value);
}

template <typename T, typename Compare>
void BinarySearchTree<T, Compare>::remove(const T& key) {
    bool removed = false;
    root = removeRec(root, key, removed);
    if (!removed) {
        throw ContainerException(205, "BinarySearchTree", "Ёлемент дл€ удалени€ не найден в дереве.");
    }
}

template <typename T, typename Compare>
T* BinarySearchTree<T, Compare>::find(const T& key) const {
    return findRec(root, key);
}

template <typename T, typename Compare>
void BinarySearchTree<T, Compare>::view(std::ostream& os) const {
    viewRec(root, os);
}

template <typename T, typename Compare>
BSTIterator<T> BinarySearchTree<T, Compare>::begin() const {
    return BSTIterator<T>(findMin(root), root);
}

template <typename T, typename Compare>
BSTIterator<T> BinarySearchTree<T, Compare>::end() const {
    return BSTIterator<T>(nullptr, root);
}

template <typename T, typename Compare>
std::size_t BinarySearchTree<T, Compare>::size() const {
    return count;
}

template <typename T, typename Compare>
bool BinarySearchTree<T, Compare>::empty() const {
    return count == 0;
}

template <typename T, typename Compare>
void BinarySearchTree<T, Compare>::clear() {
    clearRec(root);
    root = nullptr;
    count = 0;
}

// явное инстанцирование
template class BinarySearchTree<Citizen>;
template class BinarySearchTree<Violation*, ViolationPtrLess>;
