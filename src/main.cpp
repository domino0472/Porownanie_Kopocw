#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <queue>
#include "ArrayHeap.h"
#include "PointerHeap.h"
#include "HeapSort.h"

using namespace std;

int main()
{
    const int N = 50000;
    vector<int> raw_data(N);

    mt19937 gen(42);
    uniform_int_distribution<> dis(1, 1000000);
    for (int &x : raw_data)
        x = dis(gen);

    auto test = [&](auto type_tag, string name)
    {
        vector<int> copy = raw_data;
        using HeapType = decltype(type_tag);

        auto start = chrono::high_resolution_clock::now();
        heapSort<HeapType>(copy);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> diff = end - start;
        cout << name << ": " << diff.count() << " s\n";
    };

    auto test_std = [&](string name)
    {
        vector<int> copy = raw_data;
        auto start = chrono::high_resolution_clock::now();

        priority_queue<int> pq;
        // Wrzucanie elementów do wbudowanego kopca
        for (int x : copy)
            pq.push(x);

        // Wyciąganie elementów z wbudowanego kopca (sortowanie)
        for (int i = copy.size() - 1; i >= 0; --i)
        {
            copy[i] = pq.top();
            pq.pop();
        }

        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double> diff = end - start;
        cout << name << ": " << diff.count() << " s\n";
    };

    cout << "Rozpoczynam testy dla N = " << N << " elementow...\n\n";

    // Wywołania wszystkich trzech testów:
    test(ArrayHeap(), "Kopiec Tablicowy");
    test(PointerHeap(), "Kopiec Wskaznikowy");
    test_std("Wbudowany Kopiec (std::priority_queue)");

    return 0;
}