#ifndef Heap_interface_H
#define Heap_interface_H

struct Node
{
    int value;
    Node *left, *right, *parent;
    Node(int v) : value(v), left(nullptr), right(nullptr), parent(nullptr) {}
};

#endif