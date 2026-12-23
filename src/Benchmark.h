#pragma once
#include <chrono>
#include "Data.h"
#include "DynamicArray.h"
#include "LinkedList.h"
#include "BST.h"

// Current time in milliseconds
double now() {
    return chrono::duration<double, milli>(
        chrono::high_resolution_clock::now().time_since_epoch()).count();
}

const string NAMES[3] = {"Dynamic Array", "Linked List", "BST"};

// An existing record, a different one for each i (7919 is a prime number)
Donor pick(Donor* data, int n, int i) { return data[(long long)i * 7919 % n]; }

// An odd ID, which no loaded record uses
int newId(int n, int i) { return 2 * (int)((long long)i * 7919 % n) + 1; }

// T is DynamicArray, LinkedList or BST. Tests it 3 times and writes the average times
template <class T>
bool benchmark(int type, Donor* data, int n, ofstream& times, ofstream& memory) {
    const string tests[8] = {"load", "insert", "search_hit", "search_miss",
                             "update", "delete", "traversal", "mixed"};
    double total[8] = {0};
    bool correct = true;

    for (int r = 0; r < 3; r++) {
        T* s = new T;
        double start = now();
        for (int i = 0; i < n; i++) s->add(data[i]);
        total[0] += now() - start;
        if (r == 0) {
            memory << n << ',' << NAMES[type] << ',' << s->memory() << ','
                   << s->peakMemory() << '\n';
            cout << "  " << NAMES[type] << ": peak " << s->peakMemory() / 1048576.0 << " MB";
        }
        int good = 0;

        start = now();
        for (int i = 0; i < 1000; i++) {
            Donor d = data[0];
            d.id = newId(n, i);
            good += s->insert(d);
        }
        total[1] += now() - start;

        start = now();
        for (int i = 0; i < 1000; i++) good += s->search(pick(data, n, i).id) != NULL;
        total[2] += now() - start;

        start = now();
        for (int i = 0; i < 1000; i++) good += s->search(newId(n, i + 1000)) == NULL;
        total[3] += now() - start;

        start = now();
        for (int i = 0; i < 1000; i++) good += s->update(pick(data, n, i));
        total[4] += now() - start;

        start = now();
        for (int i = 0; i < 1000; i++) good += s->remove(pick(data, n, i).id);
        total[5] += now() - start;

        long long sum = 0;
        start = now();
        for (int i = 0; i < 20; i++) sum += s->sumIds();
        total[6] += now() - start;

        if (good != 5000 || sum <= 0 || s->count() != n) correct = false;
        delete s;

        // Mixed test: 10,000 operations on a fresh structure
        s = new T;
        for (int i = 0; i < n; i++) s->add(data[i]);
        good = 0;
        start = now();
        for (int i = 0; i < 10000; i++) {
            int op = i % 8;
            if (op < 2) {                        // 2 inserts
                Donor d = data[0];
                d.id = newId(n, i);
                good += s->insert(d);
            }
            else if (op < 4) good += s->search(pick(data, n, i).id) != NULL;
            else if (op < 6) good += s->search(newId(n, i)) == NULL;
            else if (op == 6) good += s->update(pick(data, n, i));
            else good += s->remove(pick(data, n, i).id);
        }
        total[7] += now() - start;
        if (good != 10000) correct = false;
        delete s;
    }

    for (int t = 0; t < 8; t++)
        times << n << ',' << NAMES[type] << ',' << tests[t] << ',' << total[t] / 3 << '\n';
    cout << ", mixed " << total[7] / 3 << " ms" << endl;
    return correct;
}

void runBenchmark() {
    const int sizes[4] = {10000, 25000, 50000, 100000};
    ofstream times(projectPath("benchmarks/benchmark_results.csv"));
    ofstream memory(projectPath("benchmarks/memory_results.csv"));
    if (!times || !memory) { cout << "No benchmarks folder.\n"; return; }
    times << "records,structure,operation,ms\n";
    memory << "records,structure,bytes,peak_bytes\n";
    bool correct = true;

    for (int k = 0; k < 4; k++) {
        int n = 0;
        Donor* data = readCSV("data_scripts/donors_" + to_string(sizes[k]) + ".csv", n);
        if (data == NULL) { cout << "Dataset missing. Generate it first.\n"; return; }
        cout << "Testing " << n << " records:" << endl;
        if (!benchmark<DynamicArray>(0, data, n, times, memory)) correct = false;
        if (!benchmark<LinkedList>(1, data, n, times, memory)) correct = false;
        if (!benchmark<BST>(2, data, n, times, memory)) correct = false;
        delete[] data;
    }
    cout << (correct ? "All operations correct. " : "SOME OPERATIONS WERE WRONG. ")
         << "Logs are in the benchmarks folder.\n";
}
