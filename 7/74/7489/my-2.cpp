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

const int MAX_N = 500000 + 5;
const int MAX_E = 2000000 + 5;

int N, M, S, T, MT, ST = 1e9, MW;
struct EdgeInit {
    int x, y, t, w;
    inline void read() {
        x = read_int();
        y = read_int();
        MT = max(MT, t = read_int());
        ST = min(ST, t);
        MW = max(MW, w = read_int());
    }
} e0[MAX_E];
EdgeInit* ei[MAX_E];
int fath[MAX_N];
int E, elast[MAX_N];
struct Edge {
    int y, next;
    i64 w;
} e[MAX_E];
i64 dis[MAX_N];
int hn, h[MAX_N], ph[MAX_N];

int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}
inline void add_edge(register const EdgeInit e1) {
    e[++ E].y = e1.y;
    e[E].w = 1ll * e1.t * e1.w;
    e[E].next = elast[e1.x];
    elast[e1.x] = E;
    e[++ E].y = e1.x;
    e[E].w = 1ll * e1.t * e1.w;
    e[E].next = elast[e1.y];
    elast[e1.y] = E;
}
inline void heap_shift_up(int i) {
    register int j = i >> 1, t = h[i];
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
    register int j = i << 1, t = h[i];
    while (j <= hn) {
        j += j < hn && dis[h[j + 1]] < dis[h[j]];
        if (dis[h[j]] <  dis[t]) {
            ph[h[i] = h[j]] = i;
            i = j, j = i << 1;
        } else {
            break;
        }
    }
    ph[h[i] = t] = i;
}

int main() {
    N = read_int(), M = read_int();
    for (register int i = 1; i <= M; i ++) e0[i].read();
    if (!MT) return printf("0 0\n"), 0;
    S = read_int(), T = read_int();
    for (register int i = 1; i <= M; i ++) fath[e0[i].t] ++;
    for (register int i = 1; i <= MT; i ++) fath[i] += fath[i - 1];
    for (register int i = M; i >= 1; i --) ei[fath[e0[i].t] --] = e0 + i;
    int ans_t = 0;
    if (ST < MT) {
        for (register int i = 0; i <= N; i ++) fath[i] = i;
        for (register auto it = ei + 1, itt = ei + 1 + M; ; ans_t ++) {
            for (; it != itt && (*it)->t <= ans_t ; it ++) {
                fath[get_fath((*it)->x)] = get_fath((*it)->y);
                add_edge(**it);
            }
            if (get_fath(S) == get_fath(T)) break;
        }
    } else {
        ans_t = MT;
        for (register auto it = ei + M; it != ei; it --) {
            add_edge(**it);
        }
    }
    if (!MW) return printf("%d 0\n", ans_t), 0;
    for (register int i = 1; i <= N; i ++) dis[i] = 1e18;
    for (register int i = 1; i <= N; i ++) h[i] = ph[i] = i;
    hn = N, dis[S] = 0, heap_shift_up(ph[S]);
    for (register int u; hn && (u = h[1]) != T; ) {
        h[1] = h[hn --], ph[h[1]] = 1, ph[u] = 0, heap_shift_down(1);
        for (register int j = elast[u]; j; j = e[j].next) {
            register int v = e[j].y;
            register i64 w = dis[u] + e[j].w;
            if (dis[v] > w) dis[v] = w, heap_shift_up(ph[v]);
        }
    }
    printf("%d %lld\n", ans_t, dis[T]);
    return 0;
}
