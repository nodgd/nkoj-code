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
const int MAX_SEG = 4000000 + 5;

int N, A;
int a[MAX_N], ar[MAX_N], ans[MAX_N];
int trs[MAX_N], trb[MAX_N];
int c[MAX_N];

void dfs(int u) {
    for (int j = a[u] + 1; j <= A; j += j & -j) {
        ans[u] -= c[j];
    }
    for (int j = a[u]; j >= 1; j -= j & -j) {
        c[j] ++;
    }
    for (int v = trs[u]; v; v = trb[v]) {
        dfs(v);
    }
    for (int j = a[u] + 1; j <= A; j += j & -j) {
        ans[u] += c[j];
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        ar[i] = a[i] = read_int();
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        trb[i] = trs[fa];
        trs[fa] = i;
    }
    dfs(1);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}