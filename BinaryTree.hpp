#ifndef BINARY_TREE_HPP
#define BINARY_TREE_HPP

#include <iostream>

template <typename Type>
struct Node {
  Type item{};
  Node<Type>* left{ nullptr };
  Node<Type>* right{ nullptr };
};

template <typename Type>
class BinaryTree {
public:
  BinaryTree() {} // default constructor
  BinaryTree(const BinaryTree<Type>& objToCopy); // copy constructor
  BinaryTree& operator=(const BinaryTree& b); // = operator
  ~BinaryTree(); //Destructor: Deallocates memory
  void insert(Type item);  //Inserts a node into the tree
  void preOrder(std::ostringstream& out);//Outputs a pre-order traversal of the tree
  void inOrder(std::ostringstream& out); //Outputs an in-order traversal of the tree
  void postOrder(std::ostringstream& out);//Outputs a post-order traversal of the tree
  int nodeCount();//Calculates the number of items in the tree
  Node<Type>* find(Type item);//Returns a node that contains the given value
  Node<Type>* findRightMostNode(Node<Type>* find);//Given the *find node, it traverses the tree to find the right most node from that branch.
  void remove(Type item); //Removes the node from the tree
  int  height(); // returns the height of the binary tree
  int leavesCount(); // returns the number of leaves within the tree

protected:
  Node<Type>* root{ nullptr };

private: // helpers
  void destroy(Node<Type>* curr);
  void insert(Type item, Node<Type>* curr);
  void preOrder(std::ostringstream& out, Node<Type>* curr);
  void postOrder(std::ostringstream& out, Node<Type>* curr);
  void inOrder(std::ostringstream& out, Node<Type>* curr);
  int nodeCount(Node<Type>* curr);
  int leavesCount(Node<Type>* curr);
  Node<Type>* find(Type item, Node<Type>* curr);
  Node<Type> *findParent(Type item);
  Node<Type> *findParent(Type item, Node<Type> *curr);
  Node<Type>* remove(Type item, Node<Type>* curr);
  int height(Node<Type>* curr);
  void copyTree(Node<Type>* curr);
};

template <typename Type>
BinaryTree<Type>::~BinaryTree() { // destructor deallocates memory
  destroy(root);
  root = nullptr;
}

template <typename Type>
BinaryTree<Type>::BinaryTree(const BinaryTree<Type>& b) {
  copyTree(b.root);
}

template <typename Type>
BinaryTree<Type>& BinaryTree<Type>::operator=(const BinaryTree<Type>& b) {
  copyTree(b.root);
  return *this;
}

template <typename Type>
void BinaryTree<Type>::destroy(Node<Type>* curr) { // helps destructor deallocate binary tree
  if (curr) {
    destroy(curr->left);
    destroy(curr->right);
    delete curr;
  }
}

template <typename Type>
void BinaryTree<Type>::insert(Type item) {//Inserts a node into the tree
  if (!root) {
    root = new Node<Type>;
    root->item = item;
    root->left = nullptr;
    root->right = nullptr;
  }
  else {
    insert(item, root);
  }
}

template <typename Type> //Inserts a node into the tree
void BinaryTree<Type>::insert(Type item, Node<Type>* curr) {
  if (item < curr->item) {
    if (!curr->left) {
      auto tmp = new Node<Type>;
      tmp->item = item;
      tmp->right = nullptr;
      tmp->left = nullptr;
      curr->left = tmp;
    }
    else {
      insert(item, curr->left);
    }// this ends inner if
  }// ends outer if
  else {
    if (!curr->right) {
      auto tmp = new Node<Type>;
      tmp->item = item;
      tmp->right = nullptr;
      tmp->left = nullptr;
      curr->right = tmp;
    }
    else {
      insert(item, curr->right);
    }
  }
}

template <typename Type>//Outputs a pre-order traversal of the tree
void BinaryTree<Type>::preOrder(std::ostringstream& out) {
  preOrder(out, root);
}

template <typename Type>
void BinaryTree<Type>::preOrder(std::ostringstream& out, Node<Type>* curr) {
  if (curr) {
    out << curr->item << " ";
    preOrder(out, curr->left);
    preOrder(out, curr->right);
  }
}

template <typename Type>//Outputs an in-order traversal of the tree
void BinaryTree<Type>::inOrder(std::ostringstream& out) {
  inOrder(out, root);
  std::string tmp = out.str();
  if (!tmp.empty()) { // fix trailing whitespace
    tmp.pop_back();
  }
  out.str(tmp);
}

template <typename Type>
void BinaryTree<Type>::inOrder(std::ostringstream& out, Node<Type>* curr) {
  if (curr) {
    inOrder(out, curr->left);
    out << curr->item << " ";
    inOrder(out, curr->right);
  }
}

template <typename Type> //Outputs a post order traversal of the tree
void BinaryTree<Type>::postOrder(std::ostringstream& out) {
  postOrder(out, root);
}

template <typename Type>
void BinaryTree<Type>::postOrder(std::ostringstream& out, Node<Type>* curr) {
  if (curr) {
    postOrder(out, curr->left);
    postOrder(out, curr->right);
    out << curr->item << " ";
  }
}

template <typename Type> // returns the number of nodes in the tree
int BinaryTree<Type>::nodeCount() {
  return nodeCount(root);
}

template <typename Type>
int BinaryTree<Type>::nodeCount(Node<Type>* curr) {
  if (curr) {
    return 1 + nodeCount(curr->left) + nodeCount(curr->right);
  }
  else {
    return 0;
  }
}

template <typename Type> // returns the number of leaf nodes contained in the tree
int BinaryTree<Type>::leavesCount() {
  return leavesCount(root->left) + leavesCount(root->right);
}

template <typename Type>
int BinaryTree<Type>::leavesCount(Node<Type>* curr) {
  if (curr) {
    if (curr->left == nullptr && curr->right == nullptr) {
      return 1;
    }
    else {
      return leavesCount(curr->left) + leavesCount(curr->right);
    }
  }
  return 0;
}


template <typename Type> // returns a pointer to the node containing the requested item, otherwise null
Node<Type>* BinaryTree<Type>::find(Type item) {
  return find(item, root);
}


template <typename Type> // recursive helper for find. binary tree search
Node<Type>* BinaryTree<Type>::find(Type item, Node<Type>* curr) {
  if (curr) {
    if (curr->item == item) {
      return curr;
    }
    else if (curr->item > item) {
      return find(item, curr->left);
    }
    else if (curr->item < item) {
      return find(item, curr->right);
    }
  }

  return nullptr;
}

template <typename Type> // recursive helper for find. binary tree search
Node<Type>* BinaryTree<Type>::findParent(Type item) {
  return findParent(item, root);
}

template <typename Type> // recursive helper for find. binary tree search
Node<Type>* BinaryTree<Type>::findParent(Type item, Node<Type>* curr) {
  if (curr) {
    if (curr->left && curr->left->item == item || curr->right && curr->right->item == item) {
      return curr;
    }
    if (curr->item > item) {
      return findParent(item, curr->left);
    }
    if (curr->item < item) {
      return findParent(item, curr->right);
    }
  }
  return nullptr;
}


template <typename Type> // returns a pointer to the rightmost node in the tree.
Node<Type>* BinaryTree<Type>::findRightMostNode(Node<Type>* curr) {
  if (curr) {
    if (curr->right == nullptr) {
      return curr;
    }
    else return findRightMostNode(curr->right);
  }
  return nullptr;
}

template <typename Type> // deletes the selected node from the tree
void BinaryTree<Type>::remove(Type item) {
  // find the node you wish to delete
  remove(item, find(item));
}

template <typename Type>
Node<Type>* BinaryTree<Type>::remove(Type item, Node<Type>* curr) {
  if (curr) {
    Node<Type>* toDelete;

    if (curr->right == nullptr && curr->left == nullptr) { // leaf
      toDelete = curr;
      curr = findParent(item);
      if (curr) {
        if (curr->left->item == item) { // item is left child
          curr->left = nullptr;
          delete toDelete;
          return curr;
        }
        else { // item is right child
          curr->right = nullptr;
          delete toDelete;
          return curr;
        }
      }
      else { // remove root node
        destroy(root);
        return nullptr;
      }
    }
  //   If the left pointer is null, replace the node with the right branch
    else if (curr->left == nullptr) {
      toDelete = curr->right;
      curr->right = toDelete->right;
      curr->left = toDelete->left;
      curr->item = toDelete->item;
      delete toDelete;
      return curr;
    }
  // else If the right pointer is null, replace the node with the left branch
    else if (curr->right == nullptr) { // only left branch
      toDelete = curr->left;
      curr->left = toDelete->left;
      curr->item = toDelete->item;
      curr->right = toDelete->right;
      delete toDelete;
      return curr;
    }
  // Otherwise, replace the node's value with the value in the rightmost node of the left branch and remove the rightmost node on the left branch.
    else { // both children
      toDelete = findRightMostNode(curr->left);
      Node<Type>* parent = findParent(toDelete->item, curr->left);
      curr->item = toDelete->item;

      if (parent) { // parent exists left of curr
        parent->right = toDelete->left;
      }
      else { // deleted node is directly left of curr
        curr->left = toDelete->left;
      }
      delete toDelete;
    }
  }
  return nullptr;
}

template <typename Type> // returns the height of the binary tree
int BinaryTree<Type>::height() {
  if (root == nullptr) { // no tree
    return 0;
  }
  if (root->left == nullptr && root->right == nullptr) {
    return 1; // single node
  }
  // return the height of the left or right subtree's, whichever is taller.
  return std::max(height(root->left),height(root->right));
}

template <typename Type>
int BinaryTree<Type>::height(Node<Type>* curr) { // recursive helper
  if (curr) { // add one for curr level then add to left and right sub trees
    return 1 + std::max(height(curr->right),height(curr->left));
  }
  else {
    return 0;
  }
}

template <typename Type> // helps copy constructors build tree.
void BinaryTree<Type>::copyTree(Node<Type>* curr) {
  if (curr) {
    insert(curr->item);
    copyTree(curr->left);
    copyTree(curr->right);
  }
}

#endif // BINARY_TREE_HPP
