#pragma once
#include "Donor.h"

struct ListNode {
    Donor data;
    ListNode* next;
};

class LinkedList {
private:
    ListNode* head;
    ListNode* tail;
    int size;

public:
    LinkedList() {
        head = NULL;
        tail = NULL;
        size = 0;
    }
    ~LinkedList() {
        while (head != NULL) {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void add(Donor d) {                          // add at the end
        ListNode* node = new ListNode;
        node->data = d;
        node->next = NULL;
        if (head == NULL) head = node;
        else tail->next = node;
        tail = node;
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
        for (ListNode* cur = head; cur != NULL; cur = cur->next)
            if (cur->data.id == id) return &cur->data;
        return NULL;
    }

    bool remove(int id) {
        ListNode* previous = NULL;
        ListNode* cur = head;
        while (cur != NULL && cur->data.id != id) {
            previous = cur;
            cur = cur->next;
        }
        if (cur == NULL) return false;
        if (previous == NULL) head = cur->next;
        else previous->next = cur->next;
        if (cur == tail) tail = previous;
        delete cur;
        size--;
        return true;
    }

    void show(Filter f, Pager& p) {
        for (ListNode* cur = head; cur != NULL; cur = cur->next)
            if (matches(cur->data, f)) p.show(cur->data);
    }

    long long sumIds() {
        long long sum = 0;
        for (ListNode* cur = head; cur != NULL; cur = cur->next) sum += cur->data.id;
        return sum;
    }

    int count() { return size; }
    long long peakMemory() { return memory(); }
    long long memory() { return (long long)size * sizeof(ListNode); }
};
