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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 100000 + 5;

int T, N;
char ca[MAX_N], cb[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int deg[MAX_N];

bool solve() {
    int f1 = 1, f2 = 1, u, la = 1, lb = 1, ld = 0;
    for (int i = 1; i <= N; i ++) {
        f1 &= ca[i] == cb[i];
        f2 &= ca[i] == ca[1];
    }
    if (f1) return 1;
    if (f2) return 0;
    for (int i = 1; i < N; i ++) {
        int x = ey[i << 1 | 1], y = ey[i << 1];
        la += ca[x] != ca[y];
        lb += cb[x] != cb[y];
        ld |= ++ deg[x] >= 3 || ++ deg[y] >= 3;
    }
    if (lb == N) return 0;
    if (ld) return 1;
    for (u = 1; u <= N && deg[u] > 1; u ++);
    if (ca[u] != cb[u]) la --;
    return la >= lb;
}

int main() {
    for (T = read_int(); T --; ) {
        N = read_int();
        read_string(ca + 1);
        read_string(cb + 1);
        for (int i = 1, j = 2; i < N; i ++) {
            int x = read_int(), y = read_int();
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        printf(solve() ? "TAK\n" : "NIE\n");
        for (int i = 1; i <= N; i ++) elast[i] = deg[i] = 0;
    }
    return 0;
}