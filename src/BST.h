#pragma once
#include "Donor.h"

struct TreeNode {
    Donor data;
    TreeNode* left;
    TreeNode* right;
};

// Binary Search Tree ordered by donor ID
class BST {
private:
    TreeNode* root;
    int size;

    // Returns the new root of this part of the tree
    TreeNode* removeNode(TreeNode* node, int id) {
        if (node == NULL) return NULL;
        if (id < node->data.id) node->left = removeNode(node->left, id);
        else if (id > node->data.id) node->right = removeNode(node->right, id);
        else if (node->left != NULL && node->right != NULL) {
            // two children: copy the next bigger ID here, then delete that one
            TreeNode* smallest = node->right;
            while (smallest->left != NULL) smallest = smallest->left;
            node->data = smallest->data;
            node->right = removeNode(node->right, smallest->data.id);
        } else {
            // zero or one child
            TreeNode* child = node->left;
            if (child == NULL) child = node->right;
            delete node;
            size--;
            return child;
        }
        return node;
    }

    void destroy(TreeNode* node) {
        if (node == NULL) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    void showNode(TreeNode* node, Filter f, Pager& p) {
        if (node == NULL) return;
        showNode(node->left, f, p);
        if (matches(node->data, f)) p.show(node->data);
        showNode(node->right, f, p);
    }

    long long sumNode(TreeNode* node) {
        if (node == NULL) return 0;
        return sumNode(node->left) + node->data.id + sumNode(node->right);
    }

    int heightNode(TreeNode* node) {
        if (node == NULL) return 0;
        return 1 + max(heightNode(node->left), heightNode(node->right));
    }

public:
    BST() {
        root = NULL;
        size = 0;
    }
    ~BST() { destroy(root); }

    void add(Donor d) {
        TreeNode* parent = NULL;
        TreeNode* cur = root;
        while (cur != NULL) {                    // walk down to an empty place
            if (d.id == cur->data.id) return;
            parent = cur;
            if (d.id < cur->data.id) cur = cur->left;
            else cur = cur->right;
        }
        TreeNode* node = new TreeNode;
        node->data = d;
        node->left = NULL;
        node->right = NULL;
        if (parent == NULL) root = node;
        else if (d.id < parent->data.id) parent->left = node;
        else parent->right = node;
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
        TreeNode* cur = root;
        while (cur != NULL) {
            if (id == cur->data.id) return &cur->data;
            if (id < cur->data.id) cur = cur->left;
            else cur = cur->right;
        }
        return NULL;
    }

    bool remove(int id) {
        int before = size;
        root = removeNode(root, id);
        return size < before;
    }

    void show(Filter f, Pager& p) { showNode(root, f, p); }
    long long sumIds() { return sumNode(root); }
    int height() { return heightNode(root); }
    int count() { return size; }
    long long peakMemory() { return memory(); }
    long long memory() { return (long long)size * sizeof(TreeNode); }
};
