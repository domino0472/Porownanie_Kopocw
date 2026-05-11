#include "PointerHeap.h"

using namespace std;

PointerHeap::PointerHeap() : root(nullptr), count(0) {}

// zwalnia pamięć wywołując rekurencyjną funkcję
PointerHeap::~PointerHeap()
{
    destroyTree(root);
}

void PointerHeap::destroyTree(Node *node)
{
    if (node != nullptr)
    {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

bool PointerHeap::empty() const
{
    return count == 0;
}

int PointerHeap::top() const
{
    if (empty())
        throw out_of_range("Kopiec jest pusty!");
    return root->value;
}

// Szukanie węzła na podanej pozycji (1-based index).
Node *PointerHeap::getNodeAt(int index)
{
    if (index == 0)
        return nullptr;
    if (index == 1)
        return root;

    // Znajdujemy MSB liczby index
    int msb = 1;
    while ((msb << 1) <= index)
    {
        msb <<= 1;
    }

    Node *current = root;
    msb >>= 1;

    // Czytamy bity od lewej do prawej: 0 to lewe dziecko, 1 to prawe
    while (msb > 0 && current != nullptr)
    {
        if ((index & msb) == 0)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
        msb >>= 1;
    }
    return current;
}

void PointerHeap::push(int value)
{
    count++;
    Node *newNode = new Node(value);

    if (count == 1)
    {
        root = newNode;
        return;
    }

    Node *parent = getNodeAt(count / 2);
    newNode->parent = parent;

    // Jeśli index = parzysty lewedzie dziecko, jeśli nie - prawe
    if (count % 2 == 0)
    {
        parent->left = newNode;
    }
    else
    {
        parent->right = newNode;
    }

    // Po dodaniu naprawiamy warunek kopca w górę
    heapifyUp(newNode);
}

void PointerHeap::pop()
{
    if (empty())
        return;
    if (count == 1)
    {
        delete root;
        root = nullptr;
        count = 0;
        return;
    }

    // Pobieranie ostatniego liścia
    Node *lastNode = getNodeAt(count);

    root->value = lastNode->value;

    // Odłączanie ostatniego węzła od drzewa
    Node *parent = lastNode->parent;
    if (parent->left == lastNode)
        parent->left = nullptr;
    else
        parent->right = nullptr;

    delete lastNode;
    count--;

    // Naprawianie warunku kopca w dół
    heapifyDown(root);
}

void PointerHeap::heapifyUp(Node *node)
{
    // Dopóki węzeł ma rodzica i jest od niego większy (tworzymy Max-Heap)
    while (node->parent != nullptr && node->value > node->parent->value)
    {
        swap(node->value, node->parent->value);
        node = node->parent;
    }
}

void PointerHeap::heapifyDown(Node *node)
{
    while (node != nullptr)
    {
        Node *largest = node;

        // Szukanie największej wartości wśród obecnego węzła i jego dzieci
        if (node->left != nullptr && node->left->value > largest->value)
        {
            largest = node->left;
        }
        if (node->right != nullptr && node->right->value > largest->value)
        {
            largest = node->right;
        }

        if (largest != node)
        {
            swap(node->value, largest->value);
            node = largest;
        }
        else
        {
            break; // Warunek kopca jest spełniony, kończymy
        }
    }
}