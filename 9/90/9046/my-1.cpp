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
const int P = 1000000007;

int N, K;
int a[MAX_N];
int f[MAX_N], ff[MAX_N], g[MAX_N];
vector<int> gv[MAX_N], gg[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    a[N + 1] = 1e9;
    gv[0].push_back(0), gg[0].push_back(1);
    for (int i = 1; i <= N + 1; i ++) {
        int j = lower_bound(g, g + K + 1, a[i]) - g;
        int k = upper_bound(gv[j - 1].begin(), gv[j - 1].end(), a[i], greater<int>()) - gv[j - 1].begin();
        // printf("i=%d, j=%d, k=%d\n", i, j, k);
        f[i] = j;
        ff[i] = gg[j - 1].back() - (k ? gg[j - 1][k - 1] : 0);
        ff[i] += ff[i] < 0 ? P : 0;
        // printf("    f=%d, ff=%d\n", f[i], ff[i]);
        K = max(K, j);
        g[j] = a[i];
        if (gv[j].size() && gv[j].back() == a[i]) {
            gv[j].pop_back(), gg[j].pop_back();
        }
        gv[j].push_back(a[i]);
        int t = ff[i] + (gg[j].size() ? gg[j].back() : 0);
        t -= t >= P ? P : 0;
        gg[j].push_back(t);
    }
    printf("%d %d\n", f[N + 1] - 1, ff[N + 1]);
    return 0;
}