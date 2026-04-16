#pragma once

#include <cstddef>
#include "TreeRoot.hpp"

template<typename T>
class Map {
  public:
    Map();

    template<typename iterator>
    Map(iterator begin, iterator end);
    Map(const Map<T> &other);
    Map& operator=(const Map&);
    Map(Map&&) noexcept = default;
    Map& operator=(Map&&) noexcept = default;

    ~Map() = default;
    void insert(const T &value);
    void remove(const T &value);
    bool contains(const T &value) const;
    size_t getSize() const;

    // inorder traversal with a function
    template <typename Func>
    void inorder(Func f) const;

    void clear();

  private:
    std::unique_ptr<TreeRoot<T>> root;
    size_t size = 0;
};


/*
 * Ordered map class implementation using a binary search tree.
 */

// Constructor initializes an empty map.
template<typename T>
Map<T>::Map(): root(nullptr) {}

template<typename T>
Map<T>::Map(const Map<T> &other) : root(std::make_unique<TreeRoot<T>>(*other.root)), size(other.size) {}

template<typename T>
Map<T>& Map<T>::operator=(const Map<T> &other) {
    if (this != &other) {
        root = std::make_unique<TreeRoot<T>>(*other.root);
        size = other.size;
    }
    return *this;
}

template<typename T>
template<typename iterator>
Map<T>::Map(iterator begin, iterator end) : root(nullptr) {
    for (auto it = begin; it != end; ++it) {
        insert(*it);
    }
}

template<typename T>
void Map<T>::insert(const T &value) {
    if (root == nullptr) {
        root = std::make_unique<TreeRoot<T>>(value);
        size = 1;
    } else {
        if(root->insert(value)) {
            size++;
        }
    }
}

template<typename T>
void Map<T>::remove(const T &value) {
    if (root != nullptr && root->remove(value)) {
        size--;
    }
}

template<typename T>
template<typename Func>
void Map<T>::inorder(Func f) const {
    if (root != nullptr) {
        root->inorder(f);
    }
    std::cout << std::endl;
}

template<typename T>
size_t Map<T>::getSize() const {
    return size;
}

template<typename T>
bool Map<T>::contains(const T &value) const {
    if (root == nullptr) {
        return false;
    }
    return root->contains(value);
}

template<typename T>
void Map<T>::clear() {
    root.reset();
    size = 0;
}
