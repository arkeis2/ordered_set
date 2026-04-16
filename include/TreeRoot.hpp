#pragma once

#include "TreeNode.hpp"

template <typename T>
class TreeRoot {
  public:
    TreeRoot(const T val);
    TreeRoot(const TreeRoot<T> &other);
    bool insert(const T &value);
    bool remove (const T &value);

    template <typename Func>
    void inorder(Func f) const;
    bool contains(const T &value) const;
    TreeNode<T> *getRoot() const { return root.get(); }
  private:
    std::unique_ptr<TreeNode<T>> root;
};

// Implementation

template<typename T>
TreeRoot<T>::TreeRoot(const T val) {
    root = std::make_unique<TreeNode<T>>(val);
}

template <typename T>
TreeRoot<T>::TreeRoot(const TreeRoot<T> &other) {
    if (other.root) {
        root = std::make_unique<TreeNode<T>>(*other.root);
    } else {
        root = nullptr;
    }
}

// Insert value into the tree
template<typename T>
bool TreeRoot<T>::insert(const T &value) {
    if (value < root->getValue()) {
        if (root->getLeft() == nullptr) {
            root->setLeft(std::make_unique<TreeNode<T>>(value));
            return true;
        } else {
            return root->getLeft()->insert(value);
        }
    } else if (value > root->getValue()) {
        if (root->getRight() == nullptr) {
            root->setRight(std::make_unique<TreeNode<T>>(value));
            return true;
        } else {
            return root->getRight()->insert(value);
        }
    } else {
        // Value already exists in the tree
        return false;
    }
}

template <typename T>
bool removeHelper(const T &value, std::unique_ptr<TreeNode<T>> &node) {
    if (!node) 
      return false;
    if (value < node->getValue()) {
        if (node->getLeft() != nullptr) {
            return removeHelper(value, node->leftPtr());
        } else {
            return false; // Value not found
        }
    } else if (value > node->getValue()) {
        if (node->getRight() != nullptr) {
            return removeHelper(value, node->rightPtr());
        } else {
            return false; // Value not found
        }
    } else {
        // Value found, remove it
        if (node->getLeft() == nullptr) {
            node = std::move(node->rightPtr());
        } else if (node->getRight() == nullptr) {
            node = std::move(node->leftPtr());
        } else {
            // Node with two children: Get the inorder successor (smallest in the right subtree)
            TreeNode<T>* successor = node->getRight();
            while (successor->getLeft() != nullptr) {
                successor = successor->getLeft();
            }
            node->setValue(successor->getValue());
            return removeHelper(successor->getValue(), node->rightPtr());
        }
        return true;
    }
}

// Remove value from the tree
template<typename T>
bool TreeRoot<T>::remove(const T &value) {
  return removeHelper(value, root);
}

template<typename T>
template<typename Func>
void TreeRoot<T>::inorder(Func f) const {
    if (root != nullptr) {
        root->inorder(f);
    }
}

template<typename T>
bool TreeRoot<T>::contains(const T &value) const {
    if (value < root->getValue()) {
        if (root->getLeft() != nullptr) {
            return root->getLeft()->contains(value);
        } else {
            return false; // Value not found
        }
    } else if (value > root->getValue()) {
        if (root->getRight() != nullptr) {
            return root->getRight()->contains(value);
        } else {
            return false; // Value not found
        }
    } else {
        return true; // Value found
    }
}
