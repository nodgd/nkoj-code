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

const int MAX_N = 200000 + 5;

int N, M, nid[MAX_N];
pair<int, int> x[MAX_N];
int f[MAX_N][2], s[MAX_N], sn;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        x[i].first = read_int();
        x[i].second = i;
    }
    sort(x + 1, x + 1 + N);
    for (int i = 1; i <= N; i ++) {
        nid[x[i].second] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int a = nid[read_int()], aa;
        int l = read_int();
        for (int d = sn = 0; l && l != f[a][d]; d ^= 1, a = aa) {
            l = f[a][d] ? l % (f[a][d] - l) : l;
            f[s[++ sn] = a][d] = l;
            aa = d ? lower_bound(x + 1, x + 1 + N, make_pair(x[a].first - l, 0)) - x : 
                     upper_bound(x + 1, x + 1 + N, make_pair(x[a].first + l, N + 1)) - 1 - x;
            l -= abs(x[aa].first - x[a].first);
        }
        printf("%d\n", x[a].second);
        for (int i = 1; i <= sn; i ++) {
            f[s[i]][0] = f[s[i]][1] = 0;
        }
    }
    return 0;
}