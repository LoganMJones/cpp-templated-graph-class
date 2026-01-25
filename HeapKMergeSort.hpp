#ifndef HEAPKMERGESORT_HPP
#define HEAPKMERGESORT_HPP

template <typename T>
struct heapAddresses{
  T* subArrayCurrent; // Make this a stack array for performance. This holds all pointers to existing array values for pointer arithmetic
  T* subArrayEnd;
};
template <typename T, unsigned int K>
class MinHeap {
public:
  MinHeap(T* sourceArray, unsigned int sourceArraySize, const int (&regionIndexes)[K+1]);
  T getSmallest();
private:
  void addSubArray(T* subArrayStart, T* subArrayEnd);
  heapAddresses<T> heap[K];
  unsigned int size{ 0 };
  T* sourceArray{ nullptr };
  unsigned int sourceArraySize{ 0 };
};

template <typename T, unsigned int K>
MinHeap<T, K>::MinHeap(T* sourceArray, unsigned int sourceArraySize, const int(&regionIndexes)[K+1]) {
  this->sourceArray = sourceArray;
  this->sourceArraySize = sourceArraySize;
  for (int i = 1; i < K + 1; i++) {
    if (regionIndexes[i] - regionIndexes[i - 1]) {
      this->addSubArray(sourceArray + regionIndexes[i - 1] - regionIndexes[0], sourceArray + regionIndexes[i] - regionIndexes[0]);
    }
  }
}

template <typename T, unsigned int K>
void MinHeap<T, K>::addSubArray(T* subArrayStart, T* subArrayEnd) {

  unsigned int currIndex = size;
  heap[size].subArrayCurrent = subArrayStart;
  heap[size].subArrayEnd = subArrayEnd;
  size++;

  // Work upward. Ensure the array starting with the lowest value ends up at the top of the heap tree.
  while (currIndex > 0 && *heap[currIndex].subArrayCurrent < *heap[(currIndex - 1) / 2].subArrayCurrent) {
    //swap
    auto temp = heap[currIndex];
    heap[currIndex] = heap[(currIndex - 1) / 2];
    heap[(currIndex - 1) / 2] = temp;
    currIndex = (currIndex - 1) / 2;
  }
}

template <typename T, unsigned int K>
T MinHeap<T, K>::getSmallest() {

  // Get top, replace it with the last item to keep the tree balanced
  T retVal = *heap[0].subArrayCurrent;

  // See if this subarray has more values or not.  
  if (heap[0].subArrayCurrent < heap[0].subArrayEnd - 1) {
    // We're still within a subarray, use the next value of the subarray
    heap[0].subArrayCurrent = heap[0].subArrayCurrent + 1;
  }
  else {
    // This sub array is done.  Put the last leaf of the heap at root
    heap[0] = heap[size - 1];
    size--;
  }

  // Work downward
  unsigned int parent = 0;
  do {
    unsigned int left = 2 * parent + 1;
    unsigned int right = 2 * parent + 2;
    if (left >= size) {
      return retVal;
    }
    if (right < size) {
      if (*heap[left].subArrayCurrent < *heap[parent].subArrayCurrent) {
        if (*heap[right].subArrayCurrent < *heap[left].subArrayCurrent) {
          auto temp = heap[parent];
          heap[parent] = heap[right];
          heap[right] = temp;
          parent = right;
        }
        else {
          auto temp = heap[parent];
          heap[parent] = heap[left];
          heap[left] = temp;
          parent = left;
        }
      }
      else if (*heap[right].subArrayCurrent < *heap[parent].subArrayCurrent) {
        auto temp = heap[parent];
        heap[parent] = heap[right];
        heap[right] = temp;
        parent = right;
      }
      else {
        return retVal;
      }
    }
    else {
      if (*heap[left].subArrayCurrent < *heap[parent].subArrayCurrent) {
        auto temp = heap[parent];
        heap[parent] = heap[left];
        heap[left] = temp;
      }
      return retVal;
    }
  } while (true);
}

// HeapKMerge
template <typename T, unsigned int K>
class HeapKMerge : public BaseSort<T> {
public:
  HeapKMerge(const unsigned int capacity) : BaseSort<T>("Heap - K-Way Merge", capacity) {}

  void runSort();

  void findRegionIndexes(int (&lastIndexes)[K+1], const unsigned int firstIndex, const unsigned int numValues);

private:
  void runSort(int firstIndex, int lastIndex);

};

template <typename T, unsigned int K>
void HeapKMerge<T, K>::runSort() {
  runSort(0, this->capacity);
}

template <typename T, unsigned int K>
void HeapKMerge<T, K>::runSort(int firstIndex, int lastIndex) {
  int number_of_array_values = lastIndex - firstIndex; // length of current subarray
  if (number_of_array_values < 2) { // no further sorting required
    return;
  }

  int regionIndexes[K+1];
  findRegionIndexes(regionIndexes, firstIndex, number_of_array_values); // initialize regions

  for (int i = 0; i < K; i++) { // recursively sort based on number of subregions
    runSort(regionIndexes[i],regionIndexes[i+1]);
  }//end for

  T* arrayCopy = new T[number_of_array_values]; // make a copy of this->arr
  for (int i = 0; i < number_of_array_values; i++) {
    arrayCopy[i] = this->arr[firstIndex + i];
  } // end for

  MinHeap<T, K> minHeap(arrayCopy, number_of_array_values, regionIndexes);
  for (int i = 0; i < number_of_array_values; i++) { // sort minimum values from tree into the array
    this->arr[firstIndex + i] = minHeap.getSmallest();
  }// end for
  // clear temp arrays memory
  delete[] arrayCopy;
}//end priv runSort

template <typename T, unsigned int K>
void HeapKMerge<T, K>::findRegionIndexes(int (&lastIndexes)[K+1], const unsigned int firstIndex, const unsigned int numValues) {
  int remainder = numValues % K; // check for remainder
  int subLen = numValues / K; // length of the base sub array
  int curIndex = firstIndex; // index cursor

  lastIndexes[0] = curIndex;
  for (int i = 1; i < K; i++) {
    int len = subLen; // base length

    if (remainder > 0) { //check for odd case and get rid of remainder 1 at a time.
      len += 1;
      remainder -= 1;
    }

    curIndex += len;
    lastIndexes[i] = curIndex;
  }//end for

  lastIndexes[K] = firstIndex + numValues;
}// end findRegionIndexes

// template <typename T, unsigned int K>
// void HeapKMerge<T, K>::findRegionIndexes(int (&lastIndexes)[K+1], const unsigned int firstIndex, const unsigned int numValues) {
//   int regionIndexes[K*2];
//   int subSize = numValues;
//   int arrNum = K;
//   int i;
//   regionIndexes[0] = firstIndex;
//   for (i = 1; i < K * 2; i += 2) {
//     int length = subSize / arrNum;
//     if (subSize % arrNum != 0) { // remainder
//       length += 1;
//     }
//     subSize -= length; // subtract the current array from the running total
//     std::cout << "subsize" << subSize << std::endl;
//     arrNum -= 1; // update the remaining number of sub arrays.
//     std::cout << "remaining sub arrays " << arrNum << std::endl;
//     regionIndexes[i] = regionIndexes[i-1] + length; // end index
//     if (i + 1 < K * 2) {
//       regionIndexes[i + 1] = regionIndexes[i] + 1; //next start index
//     }
//   }
//
//   int count = 0;
//   for (int i = 1; i < K*2; i+=2) { // set lastIndexes array to the end index values
//     lastIndexes[count] = regionIndexes[i];
//     count++;
//   }
// }

#endif
