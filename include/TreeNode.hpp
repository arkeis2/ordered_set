#include <memory>
#include <iostream>

template <typename T>
class TreeNode {
  private:
    T value = T();
    std::unique_ptr<TreeNode<T>> left;
    std::unique_ptr<TreeNode<T>> right;

  public:
    explicit TreeNode(T val);

    // copy constructor
    TreeNode(const TreeNode<T>& other);
    TreeNode<T>* getLeft() const;
    TreeNode<T>* getRight() const;
    std::unique_ptr<TreeNode<T>>& rightPtr();
    std::unique_ptr<TreeNode<T>>& leftPtr();
    bool contains(T value) const;
    bool insert(const T &value);
    bool remove(const T &value);
    T getValue() const;


    void setValue(const T &value);
    void setLeft(std::unique_ptr<TreeNode<T>> left);
    void setRight(std::unique_ptr<TreeNode<T>> right);

    template <typename Func>
    void inorder(Func f) ;
};

// Implementation

// Constructors
template <typename T>
TreeNode<T>::TreeNode(T value) : value(std::move(value)) {}

// copy constructor
template <typename T>
TreeNode<T>::TreeNode(const TreeNode<T>& other) : value(other.value) {
    if (other.left) {
        left = std::make_unique<TreeNode<T>>(*other.left);
    }
    if (other.right) {
        right = std::make_unique<TreeNode<T>>(*other.right);
    }
}
// Getters

template <typename T>
T TreeNode<T>::getValue() const {
  return value;
}

template <typename T>
TreeNode<T>* TreeNode<T>::getLeft() const {
  return left.get();
}

template <typename T>
TreeNode<T>* TreeNode<T>::getRight() const {
  return right.get();
}

template <typename T>
std::unique_ptr<TreeNode<T>>& TreeNode<T>::rightPtr() {
    return right;
}

template <typename T>
std::unique_ptr<TreeNode<T>>& TreeNode<T>::leftPtr() {
    return left;
}

// Setters
template <typename T>
void TreeNode<T>::setValue(const T &value) {
  this->value = value;
}

template <typename T>
void TreeNode<T>::setLeft(std::unique_ptr<TreeNode<T>> left) {
  this->left = std::move(left);
}

template <typename T>
void TreeNode<T>::setRight(std::unique_ptr<TreeNode<T>> right) {
  this->right = std::move(right);
}


template <typename T>
bool TreeNode<T>::insert(const T &value) {
  if (value < this->value) {
    if (!left) {
      left = std::make_unique<TreeNode<T>>(value);
      return true;
    } else {
      return left->insert(value);
    }
  } else if (value > this->value) {
    if (!right) {
      right = std::make_unique<TreeNode<T>>(value);
      return true;
    } else {
      return right->insert(value);
    }
  }
  else {
    return false; // Duplicate value, not inserted
  }
}

template <typename T>
template <typename Func>
void TreeNode<T>::inorder(Func f) {
  if (left) {
    left->inorder(f);
  }
  f(value);
  if (right) {
    right->inorder(f);
  }
}

template <typename T>
bool TreeNode<T>::contains(T value) const {
  if (value == this->value) {
    return true;
  } else if (value < this->value) {
    return left && left->contains(value);
  } else {
    return right && right->contains(value);
  }
  return false;
}
