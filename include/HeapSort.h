#ifndef HEAP_SORT_H
#define HEAP_SORT_H
#include <vector>

template <typename HeapType>
void heapSort(std::vector<int> &arr)
{
    HeapType h;
    for (int x : arr)
        h.push(x);
    for (int i = arr.size() - 1; i >= 0; --i)
    {
        arr[i] = h.top();
        h.pop();
    }
}
#endif