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

typedef double f64;

const int MAX_N = 100000 + 5;
const int MAX_M = 300000 + 5;

int N, M;
int elast[MAX_N];
struct Edge {
    int y, next;
    f64 z;
} e[MAX_M];
f64 dis[MAX_N], dis_a[MAX_N], dis_b[MAX_N];
int hn, h[MAX_N], ph[MAX_N];

void heap_shift_up(int i) {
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
void heap_shift_down(int i) {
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
        e[i].y = read_int();
        int x = read_int();
        e[i].z = read_int() * 0.001;
        e[i].next = elast[x];
        elast[x] = i;
    }
    for (int i = 1; i <= N; i ++) {
        dis[i] = 1e20;
        dis_a[i] = 1;
        dis_b[i] = 1;
        h[i] = ph[i] = i;
    }
    hn = N;
    dis[N] = 0;
    heap_shift_up(ph[N]);
    for (int u; (u = h[1]) != 1; ) {
        h[1] = h[hn --];
        ph[u] = 0;
        ph[h[1]] = 1;
        heap_shift_down(1);
        for (int j = elast[u], v; j; j = e[j].next) {
            if (ph[v = e[j].y]) {
                dis_a[v] += dis_b[v] * e[j].z * dis[u];
                dis_b[v] *= 1 - e[j].z;
                dis[v] = dis_a[v] / (1 - dis_b[v]);
                heap_shift_up(ph[v]);
            }
        }
    }
    printf("%.15lf\n", dis[1]);
    return 0;
}