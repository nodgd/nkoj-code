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
const int MAX_M = 1000000 + 5;
const int MAX_K = 50 + 5;
const int P = 1e9 + 7;

int N, M, K;
int elast[MAX_N], ex[MAX_M], ey[MAX_M], enext[MAX_M];
int deg[MAX_N], ver[MAX_N], lp[MAX_K];
long long ans[MAX_K];

void topological_sort() {
    for (int i = 1; i <= M; i ++) deg[ey[i]] ++;
    int qh = 1, qt = 1, *q = ver;
    for (int i = 1; i <= N; i ++) {
        if (!deg[i]) q[qt ++] = i;
    }
    while (qh != qt) {
        int u = q[qh ++];
        for (int j = elast[u], v; j; j = enext[j]) {
            if (!-- deg[v = ey[j]]) q[qt ++] = v;
        }
    }
    assert(qh == N + 1);
}

mt19937 Rand;
struct Vector {
    int x[MAX_K];
    Vector() {
        memset(x, 0, sizeof(x));
    }
    Vector operator - (const Vector b) {
        Vector c;
        for (int i = 1; i <= K; i ++) {
            c.x[i] = x[i] - b.x[i], c.x[i] += c.x[i] < 0 ? P : 0;
        }
        return c;
    }
    Vector operator * (int b) {
        Vector c;
        for (int i = 1; i <= K; i ++) {
            c.x[i] = 1ll * x[i] * b % P;
        }
        return c;
    }
    void operator += (const Vector &b) {
        for (int i = 1; i <= K; i ++) {
            x[i] += b.x[i], x[i] -= x[i] >= P ? P : 0;
        }
    }
    void operator *= (int b) {
        for (int i = 1; i <= K; i ++) {
            x[i] = 1ll * x[i] * b % P;
        }
    }
} vec[MAX_N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
struct Linear {
    Vector bv[MAX_K];
    int bt[MAX_K];
    int push(Vector v, int t) {
        for (int i = 1; i <= K; i ++) {
            if (v.x[i]) {
                if (!bv[i].x[i]) {
                    bv[i] = v, bt[i] = t;
                    return 0;
                } else {
                    if (t > bt[i]) swap(bv[i], v), swap(bt[i], t);
                    v = v * bv[i].x[i] - bv[i] * v.x[i];
                }
            }
        }
        return t;
    }
} lin;

int main() {
    Rand.seed(11223344);
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        ex[i] = x, ey[i] = y, enext[i] = elast[x], elast[x] = i;
    }
    topological_sort();
    for (int i = 1; i <= N; i ++) elast[i] = 0;
    for (int i = 1; i <= M; i ++) {
        enext[i] = elast[ey[i]], elast[ey[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int u = ver[i];
        if (u <= K) {
            vec[u].x[u] = Rand() % (P - 1) + 1;
        } else {
            for (int j = elast[u]; j; j = enext[j]) {
                int v = ex[j], x = Rand() % (P - 1) + 1;
                vec[u] += vec[v] * x;
            }
        }
    }
    for (int i = 1; i <= K; i ++) {
        lp[i] = i;
        lin.push(vec[i], i);
    }
    for (int i = K + 1; i <= N; i ++) {
        int l = lin.push(vec[i], i), j;
        if (l < i) {
            for (j = 1; j <= K && lp[j] < l; j ++);
            for (; j < K; j ++) lp[j] = lp[j + 1];
            lp[K] = i;
        }
        lp[0] = 0, lp[K + 1] = i;
        for (int j = 0; j <= K; j ++) {
            ans[K - j] += max(lp[j + 1], K) - max(lp[j], K);
        }
    }
    for (int i = 0; i <= K; i ++) {
        printf("%lld\n", ans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}