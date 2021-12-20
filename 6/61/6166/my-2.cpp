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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 300000 +5;
const int MAX_E = 1000000 +5;

int N, M, K;
int E, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_E];
int dis[MAX_N], fro[MAX_N], ans[MAX_N], sp[MAX_N];
int nh, h[MAX_N], ph[MAX_N];

void heap_shift_up(int i) {
    int j = i >> 1, t = h[i];
    while (j >= 1) {
        if (dis[h[j]] > dis[t]) {
            ph[h[i] = h[j]] = i;
            i = j, j = i >> 1;
        } else break;
    }
    ph[h[i] = t] = i;
}
void heap_shift_down(int i) {
    int j = i << 1, t = h[i];
    while (j <= nh) {
        j += j < nh && dis[h[j]] > dis[h[j + 1]];
        if (dis[h[j]] < dis[t]) {
            ph[h[i] = h[j]] = i;
            i = j, j = i << 1;
        } else break;
    }
    ph[h[i] = t] = i;
}

int main(){
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        E ++, e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E;
        E ++, e[E].y = x, e[E].z = z, e[E].next = elast[y], elast[y] = E;
    }
    for (int i = 1; i <= N; i ++) {
        dis[i] = ans[i] = 1e9;
    }
    for (int i = 1; i <= K; i ++) {
        int x = sp[i] = read_int();
        dis[x] = 0, fro[x] = x;
        h[++ nh] = x, ph[x] = nh;
        heap_shift_up(nh);
    }
    for (int i = 1, x; i <= N; i ++) {
        x = h[1], h[1] = h[nh --];
        ph[x] = 0, ph[h[1]] = 1;
        heap_shift_down(1);
        for (int j = elast[x]; j; j = e[j].next) {
            int y = e[j].y;
            if (dis[y] > dis[x] + e[j].z){
                dis[y] = dis[x] + e[j].z;
                fro[y] = fro[x];
                if (!ph[y]) h[++ nh] = y, ph[y] = nh;
                heap_shift_up(ph[y]);
            }
        }
    }
    for (int i = 1; i <= E; i += 2) {
        int x = e[i + 1].y, y = e[i].y, z = e[i].z;
        if (fro[x] != fro[y]) {
            int d = dis[x] + dis[y] + z;
            ans[fro[x]] = min(ans[fro[x]], d);
            ans[fro[y]] = min(ans[fro[y]], d);
        }
    }
    for (int i = 1; i <= K; i ++) {
        write_int(ans[sp[i]] < 1e9 ? ans[sp[i]] : -1);
        write_char(i < K ? ' ' : '\n');
    }
    write_flush();
    return 0;
}