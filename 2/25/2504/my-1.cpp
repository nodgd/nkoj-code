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

const int MAX_N = 100000 + 15;

int N, M;
int a0[MAX_N];

struct SplayNode {
    int fath, son[2], cnt;
    int key, sum, max, rev;
} node[MAX_N];
struct Splay {
    int root;
    inline void update(int i) {
        register SplayNode &a = node[i];
        register SplayNode &b = node[a.son[0]];
        register SplayNode &c = node[a.son[1]];
        a.cnt = b.cnt + c.cnt + 1;
        a.sum = b.sum + c.sum + a.key;
        a.max = max(max(b.max, c.max), a.key);
    }
    inline void pushdown(int i) {
        register SplayNode &a = node[i];
        if (!i || i && !a.rev) return;
        swap(a.son[0], a.son[1]);
        a.rev ^= 1;
        if (a.son[0]) node[a.son[0]].rev ^= 1;
        if (a.son[1]) node[a.son[1]].rev ^= 1;
    }
    inline void rotate(int i, int d) {
        int j = node[i].fath;
        int k = node[j].fath;
        (!k ? root : node[k].son[j == node[k].son[1]]) = i;
        node[i].fath = k;
        node[j].fath = i;
        node[node[i].son[d ^ 1]].fath = j;
        node[j].son[d] = node[i].son[d ^ 1];
        node[i].son[d ^ 1] = j;
        node[i].cnt = node[j].cnt;
        node[i].sum = node[j].sum;
        node[i].max = node[j].max;
        update(j);
    }
    void splay(int i) {
        while (node[i].fath) {
            int j = node[i].fath;
            int k = node[j].fath;
            int di = i == node[j].son[1];
            int dj = j == node[k].son[1];
            pushdown(k);
            pushdown(j);
            pushdown(i);
            if (!k || !node[k].fath) {
                rotate(i, di);
            } else if (di == dj) {
                rotate(j, dj), rotate(i, di);
            } else {
                rotate(i, di), rotate(i, dj);
            }
        }
    }
    void build(int &i, int l, int r) {
        i = l + r >> 1;
        node[i].key = a0[i];
        if (l < i) {
            build(node[i].son[0], l, i - 1);
            node[node[i].son[0]].fath = i;
        }
        if (i < r) {
            build(node[i].son[1], i + 1, r);
            node[node[i].son[1]].fath = i;
        }
        update(i);
    }
    int get_kth(int k) {
        for (int i = root; i; ) {
            pushdown(i);
            int lc = node[node[i].son[0]].cnt;
            if (k <= lc) {
                i = node[i].son[0];
            } else if (k == lc + 1) {
                splay(i);
                return i;
            } else {
                k -= lc + 1;
                i = node[i].son[1];
            }
        }
        return -1;
    }
} tr;

int main() {
    int N = read_int();
    int M = read_int();
    for (int i = 1; i <= N; i ++) {
        a0[i + 1] = read_int();
    }
    tr.build(tr.root, 1, N + 2);
    for (; M --; ) {
        int op = read_int();
        if (op <= 2) {
            int k = read_int();
            int i = tr.get_kth(k + 1);
            if (op == 1) {
                printf("%d\n", node[i].key);
            } else {
                int d = read_int();
                node[i].key += d;
            }
        } else {
            int l = read_int();
            int r = read_int();
            int i = tr.get_kth(l);
            int j = tr.get_kth(r + 2);
            if (op == 3) {
                printf("%d\n", node[node[i].son[1]].sum);
            } else if (op == 4) {
                printf("%d\n", node[node[i].son[1]].max);
            } else {
                node[node[i].son[1]].rev ^= 1;
            }
        }
    }
    return 0;
}