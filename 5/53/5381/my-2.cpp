#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;
const i64 INF64 = 1e18;

int N, a[MAX_N];
i64 f[MAX_N];

namespace SplayTree {
    struct Node {
        int son[2], fath, siz;
        i64 val, lazy;
    } node[MAX_N];
    int root;

    void init() {
        node[root = N + 1].siz = 1;
    }
    inline void pushdown(int i) {
        i64 lz = node[i].lazy, j;
        node[i].lazy = 0;
        if (!i || !lz) return;
        if (j = node[i].son[0]) node[j].val += lz, node[j].lazy += lz;
        if (j = node[i].son[1]) node[j].val += lz, node[j].lazy += lz;
    }
    inline void update(int i) {
        node[i].siz = node[node[i].son[0]].siz + node[node[i].son[1]].siz + 1;
    }
    void rotate(int i) {
        int j = node[i].fath, k = node[j].fath;
        int c = i == node[j].son[1];
        (!k ? root : node[k].son[j == node[k].son[1]]) = i;
        node[i].fath = k;
        node[j].fath = i;
        node[node[i].son[c ^ 1]].fath = j;
        node[j].son[c] = node[i].son[c ^ 1];
        node[i].son[c ^ 1] = j;
        node[i].siz = node[j].siz;
        update(j);
    }
    void splay(int i) {
        for (int j; j = node[i].fath; rotate(i)) {
            pushdown(node[j].fath), pushdown(j), pushdown(i);
            if (node[j].fath) {
                rotate((j == node[node[j].fath].son[1]) == (i == node[j].son[1]) ? j : i);
            }
        }
    }
    inline bool check_demarc(int i, int rk, int ak) {
        return node[i].val >= 1ll * rk * ak;
    }
    void find_demarc(int ak) {
        int res = 0;
        for (int i = root, rk = 0; i; ) {
            pushdown(i);
            int l_siz = node[node[i].son[0]].siz;
            if (check_demarc(i, rk + l_siz, ak)) {
                res = i, rk += l_siz + 1, i = node[i].son[1];
            } else {
                i = node[i].son[0];
            }
        }
        splay(res);
    }
    void extend(int k, int ak) {
        find_demarc(ak);
        int i = root, j = node[i].son[1];
        int l_siz = node[node[i].son[0]].siz;
        pushdown(i);
        node[j].val += ak, node[j].lazy += ak;
        node[k].val = (l_siz + 1ll) * ak;
        node[node[i].son[1] = k].fath = i;
        node[node[k].son[1] = j].fath = k;
        update(k), update(i);
    }
    void collect_dfs(int i, i64* &f) {
        if (!i) return;
        pushdown(i);
        collect_dfs(node[i].son[0], f);
        if (i <= N) f[1] = f[0] + node[i].val, f ++;
        collect_dfs(node[i].son[1], f);
    }
    void collect(i64* f) {
        collect_dfs(root, f);
    }
}

int main() {
    scanf("%d", &N);
    SplayTree::init();
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        SplayTree::extend(i, a[i]);
    }
    SplayTree::collect(f);
    for (int i = 1; i <= N; i ++) {
        printf("%lld%c", f[i], i < N ? ' ' : '\n');
    }
    return 0;
}