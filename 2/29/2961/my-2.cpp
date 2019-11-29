#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;

inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}

inline int read_int() {
    int x = 0, f = 0;
    char ch = read_char();
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        f = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return f ? -x : x;
}

const int MAX_N = 100000 + 5;
const int MAX_M = 500000 + 5;
const int MAX_SEG = 1 << 18 | 5;

int N, M;
struct AVL {
    struct Node {
        int son[2], hei;
        int k0, k1;
        u64 l, r;
    };
    static Node node[MAX_M];
    static int total_node;
    int root;
    AVL() {
        total_node = 1;
        root = 1;
        node[1].hei = 1;
        node[1].l = 0;
        node[1].r = ~0ull >> 1;
    }
    static inline int cmp(int i, int j) {
        u64 tmp = node[i].l + node[i].r < node[j].l + node[j].r;
        return tmp < 0 ? -1 : tmp == 0 ? 0 : 1;
    }
    static inline int cmp2(int i, int j) {
        int tmp = cmp(node[i].k0, node[j].k0);
        tmp = tmp ? tmp : cmp(node[i].k1, node[i].k1);
        return tmp;
    }

    void _insert(int &i, int k, u64 l, u64 r) {
        if (i == 0) {
            i = k;
            node[k].l = l;
            node[k].r = r;
            node[k].hei = 1;
            return;
        }
        u64 mid = l + r >> 1;
        if (cmp2(i, k) == -1) {}
            
    }
    int insert(int k0, int k1) {
        int k = ++total_node;
        node[k].k0 = k0;
        node[k].k1 = k1;
        _insert(root, k, 0, ~0ull >> 1);
        return k;
    }
};
AVL avl;

struct SegmentTree {

};
SegmentTree st;


int main() {




}