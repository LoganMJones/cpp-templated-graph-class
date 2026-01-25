#ifndef ORDEREDLINKEDLIST_HPP
#define ORDEREDLINKEDLIST_HPP
#include <iostream>
#include <stdexcept>

using std::ostream;

template <typename Type>
struct Node
{
  Type data{};
  Node<Type>* next{ nullptr };
};

template <typename Type>
class OrderedLinkedList;

template <typename Type>
ostream& operator<<(ostream&, const OrderedLinkedList<Type>& list);

template <typename Type>
class OrderedLinkedList
{
public:
  OrderedLinkedList() {} // Default constructor has no code but has data members initialize themselves
  OrderedLinkedList(const OrderedLinkedList& other);
  OrderedLinkedList<Type>& operator=(const OrderedLinkedList<Type>& other);
  ~OrderedLinkedList();

  int size() const;
  bool empty() const;
  Type get(int) const;
  Type getFirst() const;
  Type getLast() const;
  void insert(const Type&);
  int find(const Type&) const;
  void remove(const Type&);
  void clear();
  OrderedLinkedList<Type> everyOtherOdd();
  OrderedLinkedList<Type> everyOtherEven();
  friend ostream& operator<< <>(ostream&, const OrderedLinkedList<Type>& list);
private:
  Node<Type>* front{ nullptr };
  Node<Type>* back{ nullptr };
  int count{ 0 };
};

template <typename Type>
OrderedLinkedList<Type>::OrderedLinkedList(const OrderedLinkedList<Type>& other) // deep copy
{ // creates a deep copy of other
  Node<Type> *tempNode = other.front;

  while (tempNode) {
    insert(tempNode->data);
    tempNode = tempNode->next;
  }// end while

}

template <typename Type>
OrderedLinkedList<Type>& OrderedLinkedList<Type>::operator=(const OrderedLinkedList& other)
{ // creates a deep copy of the rhs
  Node<Type> *tempNode = other.front;

  clear();

  while (tempNode) { // deep copy
    this->insert(tempNode->data);
    tempNode = tempNode->next;
  }//  end while

  return *this;
}

template <typename Type>
OrderedLinkedList<Type>::~OrderedLinkedList()
{ // destructor for the entire list
  while (front) {
    Node<Type> *tempNode = front;
    front = front->next;
    delete tempNode;
  }
}

template <typename Type>
int OrderedLinkedList<Type>::size() const
{ // rely on accurate count
  return count;
}

template <typename Type>
bool OrderedLinkedList<Type>::empty() const
{ // rely on accurate count
  return count == 0;
}

template <typename Type>
Type OrderedLinkedList<Type>::get(int pos) const
{//returns the item at the specified position (pos) in the list.
  if (pos >= this->count) {
    throw std::out_of_range("Item does not exist");
  }
  else {
    Node<Type> *tempNode = front;
    int currentNodeNum = 0;
    while (currentNodeNum < pos) {
      currentNodeNum++;
      tempNode = tempNode->next;
    }
    if (tempNode) {return tempNode->data;}
    else {
      throw std::out_of_range("Item does not exist");
    }
  }
}

template <typename Type>
Type OrderedLinkedList<Type>::getFirst() const
{
  if (empty()) { // empty list
    throw std::out_of_range("Item does not exist");
  }
  Type ret;
  ret = front->data;
  return ret;
}

template <typename Type>
Type OrderedLinkedList<Type>::getLast() const
{
  if (empty()) { // empty llist
    throw std::out_of_range("Item does not exist");
  }
  Type ret;
  ret = back->data;
  return ret;
}

template <typename Type>
void OrderedLinkedList<Type>::insert(const Type& item) // inserts the item into the list in the correct order.
{ // correct order is least to greatest
  Node<Type> *tempNode = new Node<Type>();
  tempNode->data = item;

  if (this->empty()) { // if the list is empty
    front = tempNode;
    back = tempNode;
    count++;
  }
  else if (item < front->data) { // front of the list
    tempNode->next = front;
    front = tempNode;
    count++;
    return;
  }
  else {
    Node<Type> *cursor = front;
    while (cursor->next != nullptr && item > cursor->next->data) { // stop one short of insertion
      cursor = cursor->next;
    }
    if (cursor->next == nullptr) { // end of the list
      tempNode->next = nullptr;
      cursor->next = tempNode;
      back = tempNode;
      count++;
    }
    else { // general case
      tempNode->next = cursor->next;
      cursor->next = tempNode;
      count++;
    }
  }
}


template <typename Type>
int OrderedLinkedList<Type>::find(const Type& item) const
{ // returns the position of the item in the list if it is found or -1 if the item is not in the list.
  Node<Type> *cursor = front;
  int index = 0;
  while (cursor){
    if (cursor->data == item) { // the item is at the front of the list
      return index;
    }
    else { // increment index and loop
      index++;
      cursor = cursor->next;
    }
  }// end while
  return -1; // was not found
}

template <typename Type>
void OrderedLinkedList<Type>::remove(const Type& item)
{ //Removes the item from the list.  If the item is not in the list this method has no effect.
  if (front == nullptr) { // empty list
    return;
  }

  if (front->data == item && front->next == nullptr) { // list of one which is the item.
    clear();
  }
  else if (front->data == item) { // front of the list
    Node<Type> *toDelete = front;
      front = front->next;
      delete toDelete;
      count--;
    }
  else { // general case
    Node<Type> *cursor = front;
    while (cursor->next != nullptr) {
      if (cursor->next->data == item) {
        Node<Type> *toDelete = cursor->next;
        cursor->next = cursor->next->next;
        if (toDelete == back) { // handle deleting the back of the list
          back = cursor;
        }
        delete toDelete;
        count--;
        return;
      }
      else {
        cursor = cursor->next;
      }
    }// end while
  }
}

template <typename Type>
void OrderedLinkedList<Type>::clear()
{ //deletes the entire list and resets it to an empty state.
  while (front != nullptr) {
    Node<Type> *cursor = front;
    front = front->next;
    delete cursor;
  }
  front = nullptr;
  back = nullptr;
  count = 0;
}

template <typename Type>
OrderedLinkedList<Type> OrderedLinkedList<Type>::everyOtherOdd()
{ //everyOtherOdd(); returns a new list that contains every other item in the list starting with the first item-index 0
  OrderedLinkedList<Type> retVal;
  if (empty()) { // empty list
    return retVal;
  }

  Node<Type> *cursor = front;
  for (int i = 0; cursor != nullptr && i < count; i++) {
    if (i % 2 == 0) { // odd for base 0
      retVal.insert(cursor->data);
    }
    cursor = cursor->next;
  }// end for
  return retVal;
}

template <typename Type>
OrderedLinkedList<Type> OrderedLinkedList<Type>::everyOtherEven()
{ //returns a new list that contains every other item in the list starting with the second item (index 1)
  OrderedLinkedList<Type> retVal;
  if (empty()) { // empty list
    return retVal;
  }

  Node<Type> *cursor = front;

  for ( int i = 0; cursor != nullptr && i < count; i++) {
    if (i % 2 == 1) { // even for base 0?
      retVal.insert(cursor->data);
    }
    cursor = cursor->next;
  } // end for
  return retVal;
}

template <typename Type>
ostream& operator<<(ostream& out, const OrderedLinkedList<Type>& list)
{ // print operator for entire list
  if (!list.empty()) { // if list exists
    Node<Type> *toPrint = list.front;
    while (toPrint != list.back) { // loop through list and print with arrow between values
      out << toPrint->data;
      toPrint = toPrint->next;
      out << "->";
    }
    out << toPrint->data;
  }
  return out;
}

#endif
