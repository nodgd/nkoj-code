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

typedef long long i64;
const int MAX_N = 100000 + 5;

int N, M;
int qlast[MAX_N], qx[MAX_N << 1], qnext[MAX_N << 1];
i64 ans[MAX_N];
struct Node {
    int fath, son[2], siz;
    int val, lazy;
    i64 sum;
} node[MAX_N];
namespace LCT {
    inline bool is_root(int i) {
        int j = node[i].fath;
        return i != node[j].son[0] && i != node[j].son[1];
    }
    inline int which_son(int i) {
        return i == node[node[i].fath].son[1];
    }
    inline void update(int i) {
        node[i].siz = node[node[i].son[0]].siz + node[node[i].son[1]].siz + 1;
        node[i].sum = node[node[i].son[0]].sum + node[node[i].son[1]].sum + node[i].val;
    }
    inline void pushdown(int i) {
        int lz = node[i].lazy, j;
        node[i].lazy = 0;
        if (j = node[i].son[0]) {
            node[j].val += lz;
            node[j].lazy += lz;
            node[j].sum += 1ll * lz * node[j].siz;
        }
        if (j = node[i].son[1]) {
            node[j].val += lz;
            node[j].lazy += lz;
            node[j].sum += 1ll * lz * node[j].siz;
        }
    }
    void rotate(int i) {
        int j = node[i].fath, k = node[j].fath;
        int c = which_son(i);
        if (!is_root(j)) node[k].son[which_son(j)] = i;
        node[i].fath = k;
        node[j].fath = i;
        node[node[i].son[c ^ 1]].fath = j;
        node[j].son[c] = node[i].son[c ^ 1];
        node[i].son[c ^ 1] = j;
        node[i].siz = node[j].siz;
        node[i].sum = node[j].sum;
        update(j);
    }
    void splay(int i) {
        for (int j; !is_root(i); rotate(i)) {
            if (!is_root(j = node[i].fath)) pushdown(node[j].fath);
            pushdown(j), pushdown(i);
            if (!is_root(j)) rotate(which_son(i) == which_son(j) ? j : i);
        }
    }
    void access(int i) {
        for (int j = 0; i; j = i, i = node[i].fath) {
            splay(i), pushdown(i);
            node[i].son[1] = j;
            update(i);
        }
    }
    void modify(int i, int v) {
        access(i), splay(i);
        node[i].val += v, node[i].lazy += v;
        node[i].sum += 1ll * v * node[i].siz;
    }
    i64 query(int i) {
        access(i), splay(i);
        return node[i].sum;
    }
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 2; i <= N; i ++) {
        node[i].fath = read_int();
        node[i].siz = 1;
    }
    for (int i = 1, j = 1; i <= M; i ++) {
        int l = read_int() - 1, r = read_int(), x = read_int();
        qx[j] = x, qnext[j] = qlast[l], qlast[l] = j ++;
        qx[j] = x, qnext[j] = qlast[r], qlast[r] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        LCT::modify(i, 1);
        for (int j = qlast[i]; j; j = qnext[j]) {
            i64 res = LCT::query(qx[j]);
            ans[j + 1 >> 1] += res * (j & 1 ? -1 : 1);
        }
    }
    for (int i = 1; i <= M; i ++) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}