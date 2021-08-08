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

int N, E, ans[MAX_N];
struct Circle {
    int x, y, r, id, fa;
} a[MAX_N];
inline bool operator < (const Circle &a, const Circle &b) {
    return a.r > b.r || a.r == b.r && a.id < b.id;
}
struct Event {
    int i, v;
} e[MAX_N << 1];
inline bool operator < (const Event &a, const Event &b) {
    return a.v < b.v || a.v == b.v && a.i < b.i;
}
struct TreapNode {
    int val, up, son[2];
} node[MAX_N];
struct Treap {
    int root;
    void rotate(int &i, int c) {
        int j = node[i].son[c];
        node[i].son[c] = node[j].son[c ^ 1];
        node[j].son[c ^ 1] = i;
        i = j;
    }
    void __insert(int &i, int j) {
        if (!i) return (void)(i = j);
        int c = node[i].val < node[j].val;
        __insert(node[i].son[c], j);
        // if (node[i].up < node[node[i].son[c]].up) rotate(i, c);
    }
    void insert(const Event &e) {
        node[e.i] = (TreapNode) {e.v, rand(), 0, 0};
        __insert(root, e.i);
    }
    int merge(int i, int j) {
        if (!i || !j) return i + j;
        if (node[i].up > node[j].up) {
            node[i].son[1] = merge(node[i].son[1], j);
            return i;
        } else {
            node[j].son[0] = merge(i, node[j].son[0]);
            return j;
        }
    }
    void __erase(int &i, int j) {
        if (i == j) return (void)(i = merge(node[i].son[0], node[i].son[1]));
        int c = node[i].val < node[j].val;
        __erase(node[i].son[c], j);
    }
    void erase(const Event &e) {
        __erase(root, e.i);
    }
    void find_prev_next(int v, int &jl, int &jr) {
        jl = jr = 0;
        for (int i = root; i; ) {
            if (node[i].val <= v) {
                jl = i, i = node[i].son[1];
            } else {
                jr = i, i = node[i].son[0];
            }
        }
    }
} s;

void update(int j, int i) {
    if (a[j].fa < i) return;
    int x = a[i].x - a[j].x, y = a[i].y - a[j].y, r = a[i].r + a[j].r;
    if (1ll * x * x + 1ll * y * y - 1ll * r * r <= 0) a[j].fa = i;
}
void solve_one_axis(int L, int Mid, int R) {
    E = 0;
    for (int i = L; i <= Mid; i ++) {
        if (a[i].fa != i) continue;
        e[++ E] = (Event) {i - N, a[i].x - a[i].r};
        e[++ E] = (Event) {i + N, a[i].x + a[i].r};
    }
    if (!E) return;
    for (int i = Mid + 1; i <= R; i ++) {
        if (a[i].fa < L) continue;
        e[++ E] = (Event) {i, a[i].x - a[i].r};
        e[++ E] = (Event) {i, a[i].x + a[i].r};
    }
    sort(e + 1, e + 1 + E);
    for (int i = 1, j, jl, jr; i <= E; i ++) {
        if ((j = e[i].i) < 0) {
            j += N;
            s.insert((Event) {j, a[j].y});
        } else if (j > N) {
            j -= N;
            s.erase((Event) {j, a[j].y});
        } else {
            s.find_prev_next(a[j].y, jl, jr);
            if (jl) update(j, jl);
            if (jr) update(j, jr);
        }
    }
}
void solve(int L, int R) {
    if (L == R) return;
    int Mid = L + R >> 1;
    solve(L, Mid);
    solve_one_axis(L, Mid, R);
    for (int i = L; i <= R; i ++) swap(a[i].x, a[i].y);
    solve_one_axis(L, Mid, R);
    for (int i = L; i <= R; i ++) swap(a[i].x, a[i].y);
    solve(Mid + 1, R);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int();
        a[i].y = read_int();
        a[i].r = read_int();
        a[i].id = i;
    }
    sort(a + 1, a + N + 1);
    for (int i = 1; i <= N; i ++) a[i].fa = i;
    solve(1, N);
    for (int i = 1; i <= N; i ++) {
        ans[a[i].id] = a[a[i].fa].id;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}