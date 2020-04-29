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

const int MAX_N = 20000 + 5;
const int MAX_M = 50000 + 5;

int N, M, Q;
int ei[MAX_M];
struct Edge {
    int x, y, z, f;
} e[MAX_M];
struct Query {
    int k, d;
} q[MAX_M];

inline bool cmp_by_edge(int i, int j) {
    return e[i].f < e[j].f || e[i].f == e[j].f && e[i].z < e[j].z;
}

struct UnionSet {
    int fath[MAX_N], size[MAX_N];
    int s[MAX_N], top;
    int get_fath(int i) {
        for (; i != fath[i]; i = fath[i]);
        return i;
    }
    void init() {
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
            size[i] = 1;
        }
    }
    bool merge(int i, int j) {
        i = get_fath(i);
        j = get_fath(j);
        if (i != j) {
            swap(i, size[i] < size[j] ? j : i);
            fath[j] = i;
            size[i] += size[j];
            s[top ++] = j;
            return true;
        }
        return false;
    }
    void back_to(int top_) {
        while (top > top_) {
            int j = s[-- top];
            int i = fath[j];
            size[i] -= size[j];
            fath[j] = j;
        }
    }
} u;

void solve(int L, int R, int E, i64 ans) {
    int utop0 = u.top;
    sort(ei + 1, ei + 1 + E, cmp_by_edge);
    for (int i = L; i <= R; i ++) {
        e[q[i].k].f = -1;
        u.merge(e[q[i].k].x, e[q[i].k].y);
    }
    for (int i = 1; i <= E; i ++) {
        if (e[ei[i]].f == 0 && u.merge(e[ei[i]].x, e[ei[i]].y)) {
            e[ei[i]].f = 1;
        }
    }
    u.back_to(utop0);
    for (int i = 1; i <= E; i ++) {
        if (e[ei[i]].f == 1) {
            ans += e[ei[i]].z; 
            u.merge(e[ei[i]].x, e[ei[i]].y);
        }
    }
    int utop1 = u.top;
    for (int i = 1; i <= E; i ++) {
        if (e[ei[i]].f == 0 && u.merge(e[ei[i]].x, e[ei[i]].y)) {
            e[ei[i]].f = -1;
        }
    }
    u.back_to(utop1);
    sort(ei + 1, ei + 1 + E, cmp_by_edge);
    int EE = 0;
    for (int i = 1; i <= E; i ++) {
        EE = e[ei[i]].f == -1 ? i : EE;
        e[ei[i]].f = 0;
    }
    if (L == R) {
        e[q[L].k].z = q[L].d;
        sort(ei + 1, ei + 1 + EE, cmp_by_edge);
        printf("%lld\n", ans + e[ei[1]].z);
    } else {
        int Mid = L + R >> 1;
        solve(L, Mid, EE, ans);
        solve(Mid + 1, R, EE, ans);
    }
    u.back_to(utop0);
}

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    u.init();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int();
        e[i].y = read_int();
        e[i].z = read_int();
        ei[i] = i;
    }
    sort(ei + 1, ei + 1 + M, cmp_by_edge);
    for (int i = 1; i <= Q; i ++) {
        q[i].k = read_int();
        q[i].d = read_int();
    }
    solve(1, Q, M, 0);
    return 0;
}