#pragma once
#include "Donor.h"

class DynamicArray {
private:
    Donor* data;
    int size;
    int capacity;

    int findIndex(int id) {
        for (int i = 0; i < size; i++)
            if (data[i].id == id) return i;
        return -1;
    }

public:
    DynamicArray() {
        size = 0;
        capacity = 10;
        data = new Donor[capacity];
    }
    ~DynamicArray() { delete[] data; }

    void add(Donor d) {
        if (size == capacity) {                  // full: make it double
            capacity = capacity * 2;
            Donor* bigger = new Donor[capacity];
            for (int i = 0; i < size; i++) bigger[i] = data[i];
            delete[] data;
            data = bigger;
        }
        data[size] = d;
        size++;
    }

    bool insert(Donor d) {                       // add only if ID is new
        if (search(d.id) != NULL) return false;
        add(d);
        return true;
    }

    bool update(Donor d) {
        Donor* found = search(d.id);
        if (found == NULL) return false;
        *found = d;
        return true;
    }

    Donor* search(int id) {
        int i = findIndex(id);
        if (i == -1) return NULL;
        return &data[i];
    }

    bool remove(int id) {
        int i = findIndex(id);
        if (i == -1) return false;
        data[i] = data[size - 1];                // last record fills the gap
        size--;
        return true;
    }

    void show(Filter f, Pager& p) {
        for (int i = 0; i < size; i++)
            if (matches(data[i], f)) p.show(data[i]);
    }

    long long sumIds() {
        long long sum = 0;
        for (int i = 0; i < size; i++) sum += data[i].id;
        return sum;
    }

    Donor at(int i) { return data[i]; }          // used for saving
    int count() { return size; }
    long long memory() { return (long long)capacity * sizeof(Donor); }

    // While resizing, the old array (half size) and the new one both exist
    long long peakMemory() {
        if (capacity == 10) return memory();
        return memory() + memory() / 2;
    }
};
