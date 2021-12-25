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

int N, M;
int fath[MAX_N], fsz[MAX_N], moth[MAX_N], mom[MAX_N];
struct Edge {
    int y, z, ne, nee;
} e[MAX_N << 1];
int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}
int get_moth(int u) {
    return u == moth[u] ? u : moth[u] = get_moth(moth[u]);
}
int get_nee(int i) {
    return i == e[i].nee ? i : e[i].nee = get_nee(e[i].nee);
}

int tr[MAX_N], total_node, total_leaf;
struct Node {
    int ls, rs, cnt;
} node[MAX_N * 60];
struct Leaf {
    int vis, cnt, ehd;
    inline void push(int j);
    inline int pop();
} leaf[MAX_N * 3];
inline void new_leaf(int &i, int vis) {
    if (!i) i = ++ total_leaf;
    leaf[i].vis |= vis;
}
inline void Leaf::push(int j) {
    if (ehd) e[j].ne = ehd, e[j].nee = e[ehd].nee;
    ehd = j, cnt = vis;
}
inline int Leaf::pop() {
    int t = ehd;
    ehd = e[ehd].ne;
    cnt = vis && ehd;
    return t;
}
inline void merge_leaf(int &i, int j) {
    if (!i || !j) return i += j, (void)0;
    leaf[i].vis |= leaf[j].vis;
    int &ih = leaf[i].ehd, jh = leaf[j].ehd;
    if (!ih || !jh) ih += jh;
    else j = get_nee(ih), e[j].ne = e[j].nee = jh;
    leaf[i].cnt = leaf[i].vis && ih;
}

#define mid (l + r >> 1)
inline void segment_update(int i, int l, int r) {
    int lc = node[node[i].ls].cnt, rc = node[node[i].rs].cnt;
    node[i].cnt = (l < mid ? lc : leaf[lc].cnt) + (mid + 1 < r ? rc : leaf[rc].cnt);
}
void segment_add_key(int &i, int l, int r, int mk) {
    i = i ? i : ++ total_node;
    if (l == r) return new_leaf(node[i].cnt, 1);
    mk <= mid ? 
    segment_add_key(node[i].ls, l, mid, mk) :
    segment_add_key(node[i].rs, mid + 1, r, mk);
}
void segment_push_edge(int &i, int l, int r, int mk, int me) {
    i = i ? i : ++ total_node;
    if (l == r) return new_leaf(node[i].cnt, 0), leaf[node[i].cnt].push(me);
    mk <= mid ? 
    segment_push_edge(node[i].ls, l, mid, mk, me) :
    segment_push_edge(node[i].rs, mid + 1, r, mk, me);
    segment_update(i, l, r);
}
int segment_pop_edge(int i, int l, int r) {
    if (!i || !node[i].cnt) return 0;
    if (l == r) return leaf[node[i].cnt].pop();
    int lc = node[node[i].ls].cnt;
    if (l == mid) lc = leaf[lc].cnt;
    int res =  lc ? 
    segment_pop_edge(node[i].ls, l, mid) :
    segment_pop_edge(node[i].rs, mid + 1, r);
    return segment_update(i, l, r), res;
}
void segment_merge(int &i, int j, int l, int r) {
    if (!i || !j) return i += j, (void)0;
    if (l == r) return merge_leaf(node[i].cnt, node[j].cnt);
    segment_merge(node[i].ls, node[j].ls, l, mid);
    segment_merge(node[i].rs, node[j].rs, mid + 1, r);
    segment_update(i, l, r);
}
#undef mid

int main() {
    N = read_int(), M = read_int();
    for (int u = 1; u <= N; u ++) {
        fath[u] = moth[u] = u, fsz[u] = 1;
        int k = read_int() + 1;
        segment_add_key(tr[u], 1, N, k);
    }
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int() + 1, y = read_int() + 1, z = read_int() + 1;
        e[j] = (Edge){y, z, 0, j};
        segment_push_edge(tr[x], 1, N, z, j ++);
        e[j] = (Edge){x, z, 0, j};
        segment_push_edge(tr[y], 1, N, z, j ++);
    }
    for (int u = 1, v, j; u <= N;) {
        do j = segment_pop_edge(tr[u], 1, N);
        while (j && (v = get_fath(e[j].y)) == u);
        if (!j) {
            u ++;
        } else if (get_moth(v) != u) {
            moth[u] = get_moth(v), mom[u] = v, u ++;
        } else {
            for (; v != u; v = get_fath(mom[v])) {
                moth[v] = u, fath[v] = u, fsz[u] += fsz[v];
                segment_merge(tr[u], tr[v], 1, N);
            }
        }
    }
    int ms = 1e9;
    for (int u = 1; u <= N; u ++) {
        if (get_fath(u) == u && !mom[u]) {
            ms = min(ms, fsz[u]);
        }
    }
    for (int u = 1, v; u <= N; u ++) {
        int t = !mom[v = get_fath(u)] && fsz[v] == ms;
        printf("%d%c", t, u < N ? ' ' : '\n');
    }
    return 0;
}