#pragma once
#include <cstdint>
#include <random>
#include <utility>

// Implicit treap: a sequence supporting insert/erase at any position,
// random access, and range reverse -- all O(log n) expected.
// Positions are 0-based; ranges half-open [l, r).
struct Treap {
    struct Node {
        long long val;
        uint32_t pri;
        int sz = 1;
        bool rev = false;
        Node *l = nullptr, *r = nullptr;
        Node(long long v, uint32_t p) : val(v), pri(p) {}
    };

    Node* root = nullptr;
    std::mt19937 rng{0x9e3779b9u};

    static int size(Node* t) { return t ? t->sz : 0; }

    static void pull(Node* t) { t->sz = 1 + size(t->l) + size(t->r); }

    static void push(Node* t) {
        if (t->rev) {
            std::swap(t->l, t->r);
            if (t->l) t->l->rev ^= 1;
            if (t->r) t->r->rev ^= 1;
            t->rev = false;
        }
    }

    // First k elements of t into a, the rest into b.
    static void split(Node* t, int k, Node*& a, Node*& b) {
        if (!t) { a = b = nullptr; return; }
        push(t);
        if (size(t->l) >= k) {
            split(t->l, k, a, t->l);
            b = t;
        } else {
            split(t->r, k - size(t->l) - 1, t->r, b);
            a = t;
        }
        pull(t);
    }

    static Node* merge(Node* a, Node* b) {
        if (!a || !b) return a ? a : b;
        if (a->pri > b->pri) {
            push(a);
            a->r = merge(a->r, b);
            pull(a);
            return a;
        }
        push(b);
        b->l = merge(a, b->l);
        pull(b);
        return b;
    }

    int size() const { return size(root); }

    // Insert v so it becomes the element at index pos (0 <= pos <= size()).
    void insert(int pos, long long v) {
        Node *a, *b;
        split(root, pos, a, b);
        root = merge(merge(a, new Node(v, rng())), b);
    }

    // Erase the element at index pos.
    void erase(int pos) {
        Node *a, *b, *c;
        split(root, pos, a, b);
        split(b, 1, b, c);
        delete b;
        root = merge(a, c);
    }

    // Value of the element at index pos (the "kth" element, 0-based).
    long long get(int pos) {
        Node* t = root;
        while (true) {
            push(t);
            if (size(t->l) == pos) return t->val;
            if (size(t->l) > pos) {
                t = t->l;
            } else {
                pos -= size(t->l) + 1;
                t = t->r;
            }
        }
    }

    // Reverse the subsequence [l, r).
    void reverse(int l, int r) {
        Node *a, *b, *c;
        split(root, l, a, b);
        split(b, r - l, b, c);
        if (b) b->rev ^= 1;
        root = merge(merge(a, b), c);
    }
};
