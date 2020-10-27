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

const int MAX_N = 400000 + 5;
const int MAX_E = 2000000 + 5;

int N, M, S, T;
int E, elast[MAX_N], ey[MAX_E], ez[MAX_E], enext[MAX_E];
i64 dis[MAX_N];
int hn, h[MAX_N], ph[MAX_N];

inline void heap_shift_up(int i) {
    int j = i >> 1, t = h[i];
    while (j >= 1) {
        if (dis[t] < dis[h[j]]) {
            ph[h[i] = h[j]] = i;
            i = j, j = i >> 1;
        } else {
            break;
        }
    }
    ph[h[i] = t] = i;
}
inline void heap_shift_down(int i) {
    int j = i << 1, t = h[i];
    while (j <= hn) {
        j += j < hn && dis[h[j + 1]] < dis[h[j]];
        if (dis[h[j]] < dis[t]) {
            ph[h[i] = h[j]] = i;
            i = j, j = i << 1;
        } else {
            break;
        }
    }
    ph[h[i] = t] = i;
}
int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        ey[i] = read_int();
        ez[i] = read_int();
        enext[i] = elast[x];
        elast[x] = i;
    }
    S = read_int();
    T = read_int();
    for (int i = 1; i <= N; i ++) {
        dis[i] = 1e18;
        h[i] = ph[i] = i;
    }
    hn = N;
    dis[S] = 0;
    heap_shift_up(ph[S]);
    for (int u; hn && (u = h[1]) != T; ) {
        h[1] = h[-- hn];
        ph[h[1]] = 1;
        ph[u] = 0;
        heap_shift_down(1);
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (dis[v] > dis[u] + ez[j]) {
                dis[v] = dis[u] + ez[j];
                heap_shift_up(ph[v]);
            }
        }
    }
    printf("%lld\n", dis[T]);
    return 0;
}