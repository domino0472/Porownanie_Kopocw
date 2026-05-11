#ifndef ARRAY_HEAP_H
#define ARRAY_HEAP_H
#include <vector>
#include <algorithm>

class ArrayHeap
{
    std::vector<int> data;
    void siftUp(int idx)
    {
        while (idx > 0)
        {
            int p = (idx - 1) / 2;
            if (data[idx] > data[p])
            {
                std::swap(data[idx], data[p]);
                idx = p;
            }
            else
                break;
        }
    }
    void siftDown(int idx)
    {
        int n = data.size();
        while (true)
        {
            int l = 2 * idx + 1, r = 2 * idx + 2, largest = idx;
            if (l < n && data[l] > data[largest])
                largest = l;
            if (r < n && data[r] > data[largest])
                largest = r;
            if (largest != idx)
            {
                std::swap(data[idx], data[largest]);
                idx = largest;
            }
            else
                break;
        }
    }

public:
    void push(int v)
    {
        data.push_back(v);
        siftUp(data.size() - 1);
    }
    void pop()
    {
        data[0] = data.back();
        data.pop_back();
        if (!data.empty())
            siftDown(0);
    }
    int top() const { return data[0]; }
    bool empty() const { return data.empty(); }
};
#endif