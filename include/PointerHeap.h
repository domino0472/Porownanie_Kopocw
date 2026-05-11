#ifndef POINTER_HEAP_H
#define POINTER_HEAP_H

#include "HeapInterface.h"
#include <algorithm> // dla std::swap
#include <stdexcept> // dla rzucania wyjątków

class PointerHeap
{
private:
    Node *root;
    int count; // Zliczanie elementów w kopcu

    // Prywatne metody pomocnicze
    void heapifyUp(Node *node);
    void heapifyDown(Node *node);
    Node *getNodeAt(int index);
    void destroyTree(Node *node);

public:
    PointerHeap();
    ~PointerHeap();

    void push(int value);
    void pop();
    int top() const;
    bool empty() const;
};

#endif