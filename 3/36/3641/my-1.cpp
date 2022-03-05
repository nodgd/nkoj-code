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

const int MAX_N = 1 << 20 | 5;

int N;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], dfn[MAX_N][2], dfn_, c[MAX_N];
int ss[MAX_N], sb[MAX_N], bs[MAX_N], bb[MAX_N];
long long ans;

int getfath(int i) {
    return fath[i] == i ? i : fath[i] = getfath(fath[i]);
}
void dfs_b(int u) {
    dfn[u][0] = ++ dfn_;
    for (int v = bs[u]; v; v = bb[v]) dfs_b(v);
    dfn[u][1] = dfn_;
}
void dfs_s(int u) {
    for (int j = dfn[u][1]; j >= 1; j -= j & -j) ans += c[j];
    for (int j = dfn[u][0]; j >= 1; j -= j & -j) ans -= c[j];
    for (int j = dfn[u][0]; j <= N; j += j & -j) c[j] ++;
    for (int v = ss[u]; v; v = sb[v]) dfs_s(v);
    for (int j = dfn[u][0]; j <= N; j += j & -j) c[j] --;
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) fath[i] = i;
    for (int i = 1; i <= N; i ++) {
        for (int j = elast[i], k; j; j = enext[j]) {
            if (ey[j] < i) {
                fath[k = getfath(ey[j])] = i;
                sb[k] = ss[i], ss[i] = k;
            }
        }
    }
    for (int i = 1; i <= N; i ++) fath[i] = i;
    for (int i = N; i >= 1; i --) {
        for (int j = elast[i], k; j; j = enext[j]) {
            if (ey[j] > i) {
                fath[k = getfath(ey[j])] = i;
                bb[k] = bs[i], bs[i] = k;
            }
        }
    }
    dfs_b(1);
    dfs_s(N);
    printf("%lld\n", ans);
    return 0;
}