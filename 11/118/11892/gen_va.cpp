#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q;
int v[MAX_N], f[MAX_N];

namespace LCT {
    struct SplayNode {
        int son[2], fath;
    } node[MAX_N];

    int not_root(int i) {
        int j = node[i].fath;
        return j && (i == node[j].son[0] || i == node[j].son[1]);
    }
    int which_son(int i) {
        int j = node[i].fath;
        return i == node[j].son[1];
    }
    void rotate(int i) {
        int j = node[i].fath, k = node[j].fath, c = i == node[j].son[1];
        if (node[k].son[0] == j) node[k].son[0] = i;
        else if (node[k].son[1] == j) node[k].son[1] = i;
        node[node[j].fath = i].fath = k;
        node[j].son[c] = node[i].son[c ^ 1];
        node[i].son[c ^ 1] = node[node[j].son[c]].fath = j;
    }
    void splay(int i) {
        for (int j; not_root(i); rotate(i)) {
            if (not_root(j = node[i].fath)) {
                rotate(which_son(i) == which_son(j) ? j : i);
            }
        }
    }
    void access(int i) {
        for (int j = 0; i; j = i, i = node[i].fath) {
            splay(i), node[i].son[1] = j;
        }
    }
    void cut(int i) {
        access(i), splay(i);
        assert(node[i].son[0]);
        node[node[i].son[0]].fath = 0;
        node[i].son[0] = 0;
    }
    void link(int i, int j) {
        access(i), splay(i);
        assert(!node[i].fath && !node[i].son[0]);
        access(j), splay(j);
        assert(!node[i].fath);
        node[i].fath = j;
    }
    int query(int i) {
        access(i), splay(i);
        for (; node[i].son[0]; i = node[i].son[0]);
        splay(i);
        return i;
    }
}

int main() {
    assert(scanf("%d%d", &N, &Q) == 2);
    assert(1 <= N && N <= 1e5);
    assert(1 <= Q && Q <= 1e5);
    for (int i = 1; i <= N; i ++) {
        assert(scanf("%d", &v[i]) == 1);
        assert(abs(v[i]) <= 1e4);
    }
    for (int i = 1; i <= Q; i ++) {
        int op, a, b;
        assert(scanf("%d%d%d", &op, &a, &b) == 3);
        assert(1 <= op && op <= 3);
        if (op == 1) {
            assert(1 <= a && a <= N);
            assert(abs(b) <= 1e4);
            if (f[a]) LCT::cut(a);
            v[a] = b;
            f[a] = 0;
        } else if (op == 2) {
            assert(1 <= a && a <= N);
            assert(1 <= b && b <= N);
            if (f[a]) LCT::cut(a);
            v[a] = 0, f[a] = b;
            LCT::link(a, b);
        } else {
            assert(1 <= a && a <= b && b <= N);
            int ans = 0, x;
            // for (int j = a; j <= b; j ++) {
            //     for (x = j; f[x]; x = f[x]);
            //     // assert(x == LCT::query(j));
            //     ans += v[x];
            // }
            // printf("%d\n", ans);
        }
    }
    fprintf(stderr, "ok clock=%d\n", clock());
    return 0;
}