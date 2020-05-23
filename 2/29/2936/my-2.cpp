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
int ex[MAX_M], ey[MAX_M], ez[MAX_M], ef[MAX_M], ei[MAX_M << 2];
int qk[MAX_M], qd[MAX_M], fath[MAX_N], rnk[MAX_N], s[MAX_M], top;

inline int get_fath(register int x) {
    for (; fath[x] != x; x = fath[x]);
    return fath[x];
}
inline bool merge(int k) {
    register int fx = get_fath(ex[k]), fy = get_fath(ey[k]);
    if (fx == fy) return false;
    swap(fx, rnk[fx] > rnk[fy] ? fy : fx);
    fath[s[top ++] = fx] = fy;
    rnk[fx] == rnk[fy] ? s[top ++] = -fy, rnk[fy] ++ : 0;
    return true;
}

void reduse_edge(int L, int R, int* e, int E, int* ee, int &EE, i64 &ans) {
    int top_ = top;
    for (register int i = L; i <= R; i ++) merge(qk[i]), ef[qk[i]] = 1;
    for (register int i = 0; i < E; i ++) !ef[e[i]] && merge(e[i]) ? ef[e[i]] = 2, ans += ez[e[i]]: 0;
    for (register int x; top > top_; (x = s[-- top]) > 0 ? fath[x] = x : rnk[x] --);
    for (register int i = 0; i < E; i ++) ef[e[i]] == 2 && merge(e[i]);
    top_ = top;
    for (register int i = 0; i < E; i ++) ef[e[i]] == 1 || !ef[e[i]] && merge(e[i]) ? ee[EE ++] = e[i] : 0;
    for (register int i = 0; i < E; i ++) ef[e[i]] = 0;
    for (register int x; top > top_; (x = s[-- top]) > 0 ? fath[x] = x : rnk[x] --);
}
void quick_sort(int e[], int l, int r) {
    register int i = l, j = r;
    for (register int m = ez[e[l + r >> 1]]; i <= j; i <= j ? swap(e[i ++], e[j --]), 0 : 0) {
        for (; ez[e[i]] < m; i ++);
        for (; m < ez[e[j]]; j --);
    }
    l < j ? quick_sort(e, l, j), 0 : 0;
    i < r ? quick_sort(e, i, r), 0 : 0;
}
void solve(int L, int R, int* e, int E, i64 ans) {
    int top_ = top;
    if (L < R) {
        int *ee = e + E, EE = 0;
        reduse_edge(L, R, e, E, ee, EE, ans);
        int Mid = L + R >> 1;
        solve(L, Mid, ee, EE, ans);
        quick_sort(ee, 0, EE - 1);
        solve(Mid + 1, R, ee, EE, ans);
    } else {
        ez[qk[L]] = qd[L];
        quick_sort(e, 0, E - 1);
        for (register int i = 0; i < E; i ++) ans += merge(e[i]) ? ez[e[i]] : 0;
        printf("%lld\n", ans);
    }
    for (int x; top > top_; (x = s[-- top]) > 0 ? fath[x] = x : rnk[x] --);
}

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1; i <= M; i ++) {
        ex[i] = read_int();
        ey[i] = read_int();
        ez[i] = read_int();
        ei[i - 1] = i;
    }
    for (int i = 1; i <= Q; i ++) {
        qk[i] = read_int();
        qd[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    quick_sort(ei, 0, M - 1);
    solve(1, Q, ei, M, 0);
    return 0;
}