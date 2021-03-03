#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 80000 + 15;

int N, M;
int a0[MAX_N];

struct SplayNode {
    int fath, son[2], siz;
} node[MAX_N];
struct Splay {
    int root;
    inline void update(int i) {
        node[i].siz = node[node[i].son[0]].siz + node[node[i].son[1]].siz + 1;
    }
    void rotate(int i) {
        int j = node[i].fath;
        int k = node[j].fath;
        int d = i == node[j].son[1];
        (!k ? root : node[k].son[j == node[k].son[1]]) = i;
        node[i].fath = k;
        node[j].fath = i;
        node[node[i].son[!d]].fath = j;
        node[j].son[d] = node[i].son[!d];
        node[i].son[!d] = j;
        node[i].siz = node[j].siz;
        update(j);
    }
    void splay(int i, int fa = 0) {
        for (int j, k; (j = node[i].fath) != fa; rotate(i)) {
            if ((k = node[j].fath) != fa) {
                rotate((i == node[j].son[1]) == (j == node[k].son[1]) ? j : i);
            }
        }
    }
    int build(int &i, int l, int r) {
        int mid = l + r >> 1;
        node[i = a0[mid]].siz = r - l + 1;
        if (l < mid) node[build(node[i].son[0], l, mid - 1)].fath = i;
        if (mid < r) node[build(node[i].son[1], mid + 1, r)].fath = i;
        return i;
    }
    int get_next(int k, int d) {
        splay(k);
        if (!(k = node[k].son[d])) return 0;
        for (; node[k].son[!d]; k = node[k].son[!d]);
        splay(k, root);
        return k;
    }
    int get_kth(int k) {
        for (int i = root, lc; i; ) {
            if (k <= (lc = node[node[i].son[0]].siz)) {
                i = node[i].son[0];
            } else if (k == lc + 1) {
                return splay(i), i;
            } else {
                k -= lc + 1, i = node[i].son[1];
            }
        }
        return 0;
    }
} s;

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a0[i]);
    }
    s.build(s.root, 1, N);
    char op[10];
    for (int u, v, d; M --; ) {
        scanf("%s%d", op, &u);
        if (op[0] == 'T' || op[0] == 'B') {
            if (!(v = s.get_next(u, d = op[0] == 'T'))) {
                swap(node[u].son[0], node[u].son[1]);
            } else {
                node[node[v].son[!d] = node[u].son[!d]].fath = v;
                node[u].son[!d] = 0;
                s.update(v), s.update(u);
            }
        } else if (op[0] == 'I') {
            scanf("%d", &v);
            if (!v || !(v = s.get_next(u, d = v == 1))) continue;
            node[node[v].son[!d] = node[u].son[!d]].fath = v;
            node[node[u].son[d] = node[v].son[d]].fath = u;
            node[node[v].son[d] = u].son[!d] = 0;
            node[node[u].fath = v].fath = 0;
            s.update(u), s.update(s.root = v);
        } else if (op[0] == 'A') {
            s.splay(u);
            printf("%d\n", node[node[u].son[0]].siz);
        } else {
            printf("%d\n", s.get_kth(u));
        }
    }
    return 0;
}