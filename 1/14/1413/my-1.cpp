#include <stdio.h>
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

const int MAX_N = 200 + 5;
const int MAX_V = 20000 + 5;
const int MAX_E = 40000 + 5;

int N, M;
int m[MAX_N][MAX_N], nr, nc;
int E, ey[MAX_E], enext[MAX_E], elast[MAX_V];
int lin[MAX_V], vis[MAX_V], vis_, ans;

int hungary(int u) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (vis[v] != vis_) {
            vis[v] = vis_;
            if (!lin[v] || hungary(lin[v])) {
                lin[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            m[i][j] = -read_int();
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int jl = 1, jr, jc; jl <= M; jl = jr + 1) {
            for (jr = jl, jc = 0; jr <= M && m[i][jr] != -2; jc += m[i][jr] == 0, jr ++);
            if (jc) {
                nr ++;
                for (int j = jl; j < jr; j ++) {
                    if (m[i][j] == 0) {
                        m[i][j] = nr;
                    }
                }
            }
        }
    }
    for (int j = 1; j <= M; j ++) {
        for (int il = 1, ir, ic; il <= N; il = ir + 1)  {
            for (ir = il, ic = 0; ir <= N && m[ir][j] != -2; ic += m[ir][j] >= 0, ir ++);
            if (ic) {
                nc ++;
                for (int i = il; i < ir; i ++) {
                    if (m[i][j] > 0) {
                        ey[++ E] = nc;
                        enext[E] = elast[m[i][j]];
                        elast[m[i][j]] = E;
                    }
                }
            }
        }
    }
    for (int i = 1; i <= nr; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    printf("%d\n", ans);
    return 0;
}