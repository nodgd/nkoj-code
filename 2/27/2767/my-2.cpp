#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 200000 + 5;
const int INF32 = 999999999;

int N, ans, a[MAX_N], b[MAX_N];

struct TreapNode {
    int pos, tim;
    int max, lazy;
    int up, son[2];
} node[MAX_N];
struct Treap {
    int root, total_node;
    inline void __update(int i) {
        node[i].max = node[i].tim - node[i].pos;
        if (node[i].son[0]) {
            node[i].max = max(node[i].max, node[node[i].son[0]].max + node[i].lazy);
        }
        if (node[i].son[1]) {
            node[i].max = max(node[i].max, node[node[i].son[1]].max + node[i].lazy);
        }
    }
    inline void __pushdown(int i) {
        int j, lz = node[i].lazy;
        node[i].lazy = 0;
        if (j = node[i].son[0]) {
            node[j].pos -= lz;
            node[j].max += lz;
            node[j].lazy += lz;
        }
        if (j = node[i].son[1]) {
            node[j].pos -= lz;
            node[j].max += lz;
            node[j].lazy += lz;
        }
    }
    inline void __rotate(int &i, int c) {
        int j = node[i].son[c];
        node[i].son[c] = node[j].son[!c];
        node[j].son[!c] = i;
        node[j].max = node[i].max;
        __update(i);
        i = j;
    }
    void __insert(int &i, int pos, int tim) {
        if (!i) {
            i = ++ total_node;
            node[i].pos = pos;
            node[i].tim = tim;
            node[i].max = tim - pos;
            node[i].up = rand();
        } else if (pos == node[i].pos) {
            node[i].tim = max(node[i].tim, tim);
            node[i].max = max(node[i].max, tim - pos);
        } else {
            if (node[i].lazy) {
                __pushdown(i);
            }
            node[i].max = max(node[i].max, tim - pos);
            int c = pos > node[i].pos;
            __insert(node[i].son[c], pos, tim);
            if (node[node[i].son[c]].up > node[i].up) {
                __rotate(i, c);
            }
        }
    }
    void insert(int pos, int tim) {
        __insert(root, pos, tim);
    }
    void __modify(int i, int l, int r, int pos) {
        if (!i) {
            return;
        }
        if (r <= pos) {
            node[i].pos -= 1;
            node[i].max += 1;
            node[i].lazy += 1;
            return;
        }
        if (node[i].lazy) {
            __pushdown(i);
        }
        if (l < node[i].pos) {
            __modify(node[i].son[0], l, node[i].pos - 1, pos);
        }
        if (node[i].pos < pos) {
            __modify(node[i].son[1], node[i].pos + 1, r, pos);
        }
        if (node[i].pos <= pos) {
            node[i].pos --;
        }
        __update(i);
    }
    void modify(int pos) {
        __modify(root, -N, N, pos);
    }
    int __query(int i, int l, int r, int pos) {
        if (!i) {
            return -INF32;
        }
        if (r <= pos) {
            return node[i].max;
        }
        if (node[i].lazy) {
            __pushdown(i);
        }
        int res = -INF32;
        if (node[i].pos <= pos) {
            res = node[i].tim - node[i].pos;
        }
        if (l < node[i].pos) {
            res = max(res, __query(node[i].son[0], l, node[i].pos - 1, pos));
        }
        if (node[i].pos < pos) {
            res = max(res, __query(node[i].son[1], node[i].pos + 1, r, pos));
        }
        return res;
    }
    int query(int pos) {
        return __query(root, -N, N, pos);
    }
} tr;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        b[i] = read_int();
    }
    tr.insert(0, 0);
    for (int i = N; i >= 1; i --) {
        int tim = tr.query(a[i]) + a[i] + b[i];
        ans = max(ans, tim);
        tr.modify(a[i]);
        tr.insert(a[i], tim + 1);
    }
    printf("%d\n", ans);
    return 0;
}