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

const int MAX_N = 100000 + 5;

int N, M;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];

struct SplayNode {
    int fath, son[2];
    int key, sum;
} node[MAX_N];
struct LCT {
    inline bool is_root(int i) {
        register int j = node[i].fath;
        return !j || i != node[j].son[0] && i != node[j].son[1];
    }
    inline void update(int i) {
        node[i].sum = node[i].key + node[node[i].son[0]].sum + node[node[i].son[1]].sum;
    }
    inline void rotate(int i) {
        int j = node[i].fath;
        int k = node[j].fath;
        int d = i == node[j].son[1];
        (is_root(j) ? i : node[k].son[j == node[k].son[1]]) = i;
        node[i].fath = k;
        node[j].fath = i;
        node[node[i].son[d ^ 1]].fath = j;
        node[j].son[d] = node[i].son[d ^ 1];
        node[i].son[d ^ 1] = j;
        node[i].sum = node[j].sum;
        update(j);
    }
    void splay(int i) {
        while (!is_root(i)) {
            int j = node[i].fath;
            int k = node[j].fath;
            if (is_root(j)) {
                rotate(i);
            } else if ((i == node[j].son[1]) == (j == node[k].son[1])) {
                rotate(j), rotate(i);
            } else {
                rotate(i), rotate(i);
            }
        }
    }
    void access(int u) {
        for (int v = 0; u; ) {
            splay(u);
            node[u].son[1] = v;
            update(u);
            v = u;
            u = node[u].fath;
        }
    }
} tr;

void dfs_init(int u, int fa) {
    node[u].fath = fa;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_init(v, u);
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_init(1, 0);
    for (int i = 1; i <= N; i ++) {
        node[i].sum = node[i].key = read_int();
    }
    for (; M --; ) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        int u = read_int();
        int v = read_int();
        if (op == 'C') {
            tr.splay(u);
            node[u].key = v;
            tr.update(u);
        } else if (op == 'S') {
            tr.access(u);
            tr.access(v);
            tr.splay(u);
            int w = node[u].fath;
            if (w) {
                tr.splay(w);
                printf("%d\n", node[w].key + node[node[w].son[1]].sum + node[u].sum);
            } else {
                printf("%d\n", node[u].key + node[node[u].son[1]].sum);
            }
        } else if (op == 'A') {
            N ++;
            node[N].fath = u;
            node[N].key = v;
            node[N].sum = v;
        } else {
            tr.access(u);
            tr.splay(u);
            node[node[u].son[0]].fath = 0;
            node[u].son[0] = 0;
            tr.update(u);
            node[u].fath = v;
        }
    }
    return 0;
}