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

const int MAX_N = 300000 + 5;
const int MAX_M = 500000 + 5;

int N, M, K, ans;
int va[MAX_N], vb[MAX_N], ei[MAX_M];
struct Edge {
    int x, y, a, b;
    inline void read() {
        x = read_int(), y = read_int();
        a = max(va[x], va[y]);
        b = max(vb[x], vb[y]);
    }
    inline bool operator < (const Edge &t) const {
        return a < t.a;
    }
} e[MAX_M];
inline bool cmp_by_eb(int i, int j) {
    return e[i].b > e[j].b;
}

namespace LCT {
    struct SplayNode {
        int son[2], fath, siz, rev;
        int val, max;
    } node[MAX_N + MAX_M];
    int bk_cnt;

    void init() {
        for (int i = 1; i <= N; i ++) node[i].siz = 1;
        for (int i = 1; i <= M; i ++) node[i + N].val = node[i + N].max = e[i].b;
    }
    inline bool not_root(int i) {
        int j = node[i].fath;
        return j && (i == node[j].son[0] || i == node[j].son[1]);
    }
    inline int which_son(int i) {
        return i == node[node[i].fath].son[1];
    }
    inline void pushdown(int i) {
        if (!i || !node[i].rev) return;
        swap(node[i].son[0], node[i].son[1]);
        node[i].rev ^= 1;
        node[node[i].son[0]].rev ^= 1;
        node[node[i].son[1]].rev ^= 1;
    }
    inline void update_max(int i) {
        node[i].max = max(max(node[node[i].son[0]].max, node[node[i].son[1]].max), node[i].val);
    }
    void rotate(int i) {
        int j = node[i].fath, k = node[j].fath;
        int tmp = node[j].siz - node[node[j].son[0]].siz - node[node[j].son[1]].siz;
        int c = which_son(i);
        if (not_root(j)) node[k].son[which_son(j)] = i;
        node[i].fath = k;
        node[j].fath = i;
        node[node[i].son[c ^ 1]].fath = j;
        node[i].son[c ^ 1] = node[j].son[c];
        node[j].son[c] = i;
        node[i].siz = node[j].siz;
        node[j].siz = node[node[j].son[0]].siz + node[node[j].son[1]].siz + tmp;
        node[i].max = node[j].max;
        update_max(j);
    }
    void splay(int i) {
        for (int j; not_root(i); rotate(i)) {
            if (not_root(j = node[i].fath)) pushdown(node[j].fath);
            pushdown(j), pushdown(i);
            if (not_root(j)) rotate(which_son(j) == which_son(i) ? j : i);
        }
    }
    void access(int i) {
        for (int j = 0; i; j = i, i = node[i].fath) {
            splay(i), pushdown(i);
            node[i].son[1] = j, update_max(i);
        }
    }
    void make_root(int i) {
        access(i), splay(i), node[i].rev ^= 1;
    }
    int find_max(int i) {
        int mx = node[i].max;
        for (; i; ) {
            pushdown(i);
            if (node[i].val == mx) {
                return splay(i), i;
            } else if (node[node[i].son[0]].max == mx) {
                i = node[i].son[0];
            } else {
                i = node[i].son[1];
            }
        }
        assert(0);
        return 0;
    }
    void cut(int k) {
        int i = k + N, x = e[k].x, y = e[k].y;
        make_root(i), access(i);
        bk_cnt -= node[i].siz >= K;
        splay(x), node[x].fath = 0, node[i].siz -= node[x].siz;
        bk_cnt += node[x].siz >= K;
        splay(y), node[y].fath = 0, node[i].siz -= node[y].siz;
        bk_cnt += node[y].siz >= K;
    }
    void link(int k) {
        int i = k + N, x = e[k].x, y = e[k].y;
        make_root(x), make_root(y);
        if (node[x].fath) cut(find_max(y) - N);
        make_root(x), node[x].fath = i, node[i].siz += node[x].siz;
        make_root(y), node[y].fath = i, node[i].siz += node[y].siz;
        bk_cnt += node[i].siz >= K;
    }
}

int main() {
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        va[i] = read_int(), vb[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        e[i].read(), ei[i] = i;
    }
    sort(e + 1, e + 1 + M);
    sort(ei + 1, ei + 1 + M, cmp_by_eb);
    LCT::init();
    ans = 2.1e9;
    for (int i = 1, j = 1; i <= N; i ++) {
        LCT::link(i);
        for (; j <= N && LCT::bk_cnt; LCT::cut(ei[j ++]));
        ans = min(ans, e[i].a + e[ei[j]].b);
    }
    printf("%d\n", ans);
    return 0;
}