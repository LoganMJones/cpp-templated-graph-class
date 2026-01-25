#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <iostream>

class Hashtable
{
private:
  int hash(int v) const;

  int htableCapacity{ 0 };
  double loadFactor{ 0.0 };
  int* htable{ nullptr };
  int count{ 0 };
public:
  Hashtable();
  Hashtable(int);
  Hashtable(int, double);
  Hashtable(const Hashtable& other);
  Hashtable& operator=(const Hashtable& other);
  ~Hashtable();

  int size() const;
  void resize();
  int capacity() const;
  double getLoadFactorThreshold() const;
  bool empty() const;
  void insert(const int);
  void remove(int);
  bool contains(int) const;
  int indexOf(int) const;
  void clear();
  static bool isPrime(int n);
  static int nextPrime(int n);
};
#endif
