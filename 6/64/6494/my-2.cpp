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

typedef unsigned int u32;

const int MAX_N = 500000 + 5;
const int MAX_A = 100 + 5;
const u32 P = 1234567891;

int N, a[MAX_N], son[MAX_N], bro[MAX_N];
int fath[MAX_N], du[MAX_N], st[MAX_N], st_top;
u32 f[MAX_N][MAX_A];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        for (int j = 0; j < a[i]; j ++) {
            f[i][j] = 1;
        }
    }
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        bro[i] = son[fa];
        son[fa] = i;
        fath[i] = fa;
        du[fa] ++;
    }
    for (int i = 1; i <= N; i ++) {
        if (du[i] == 0) {
            st[st_top ++] = i;
        }
    }
    while (st_top) {
        int u = st[-- st_top];
        if (!-- du[fath[u]]) {
            st[st_top ++] = fath[u];
        }
        u32* fu = f[u];
        for (int v = son[u]; v; v = bro[v]) {
            u32* fv = f[v];
            for (register int j = a[u] - 1; j >= 0; j --) {
                fu[j] = 1ll * fu[j] * fv[j] % P;
            }
        }
        fu[a[u]] = fu[0];
        for (register int j = a[u] - 1; j >= 0; j --) {
            fu[j] += fu[j + 1];
            fu[j] -= fu[j] >= P ? P : 0;
        }
    }
    printf("%u\n", f[1][0]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}