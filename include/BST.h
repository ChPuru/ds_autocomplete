#ifndef BST_H
#define BST_H

#include <vector>
#include <string>
#include <functional>

template <typename T>
struct BSTNode {
    std::string key;
    T value;
    BSTNode *left, *right;

    BSTNode(std::string k, T val) : key(k), value(val), left(nullptr), right(nullptr) {}
};

template <typename T>
class BST {
public:
    BST();
    ~BST();
    void insert(const std::string& key, T value);
    T* find(const std::string& key);
    std::vector<T> findRange(const std::string& startKey, const std::string& endKey);

private:
    BSTNode<T>* root;
    BSTNode<T>* insert(BSTNode<T>* node, const std::string& key, T value);
    T* find(BSTNode<T>* node, const std::string& key);
    void findRange(BSTNode<T>* node, const std::string& startKey, const std::string& endKey, std::vector<T>& result);
    void destroy(BSTNode<T>* node);
};

template <typename T>
BST<T>::BST() : root(nullptr) {}

template <typename T>
BST<T>::~BST() {
    destroy(root);
}

template <typename T>
void BST<T>::destroy(BSTNode<T>* node) {
    if (node) {
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
}

template <typename T>
void BST<T>::insert(const std::string& key, T value) {
    root = insert(root, key, value);
}

template <typename T>
BSTNode<T>* BST<T>::insert(BSTNode<T>* node, const std::string& key, T value) {
    if (!node) {
        return new BSTNode<T>(key, value);
    }
    if (key < node->key) {
        node->left = insert(node->left, key, value);
    } else if (key > node->key) {
        node->right = insert(node->right, key, value);
    } else {
        node->value = value; 
    }
    return node;
}

template <typename T>
T* BST<T>::find(const std::string& key) {
    return find(root, key);
}

template <typename T>
T* BST<T>::find(BSTNode<T>* node, const std::string& key) {
    if (!node) return nullptr;
    if (key < node->key) {
        return find(node->left, key);
    } else if (key > node->key) {
        return find(node->right, key);
    } else {
        return &node->value;
    }
}

template <typename T>
std::vector<T> BST<T>::findRange(const std::string& startKey, const std::string& endKey) {
    std::vector<T> result;
    findRange(root, startKey, endKey, result);
    return result;
}

template <typename T>
void BST<T>::findRange(BSTNode<T>* node, const std::string& startKey, const std::string& endKey, std::vector<T>& result) {
    if (!node) return;
    if (startKey < node->key) {
        findRange(node->left, startKey, endKey, result);
    }
    if (startKey <= node->key && endKey >= node->key) {
        result.push_back(node->value);
    }
    if (endKey > node->key) {
        findRange(node->right, startKey, endKey, result);
    }
}

#endif // BST_H