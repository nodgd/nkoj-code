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

const int MAX_N = 300000 + 5;
const int P = 1000000007;

int N, M;
int a[MAX_N], b[MAX_N];
unordered_map<int,int> bp;
int nc, c[MAX_N];
int K, g[MAX_N];

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        b[i] = read_int();
        bp[b[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        if (bp.count(a[i])) {
            c[++ nc] = bp[a[i]];
        }
    }
    for (int i = 1; i <= nc; i ++) {
        int j = lower_bound(g, g + K + 1, c[i]) - g;
        K = max(K, j);
        g[j] = c[i];
    }
    printf("%d\n", K);
    return 0;
}