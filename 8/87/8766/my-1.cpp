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

const int BUFFER_SIZE_BIG = 16 << 20;
char wb[BUFFER_SIZE_BIG], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    // if (wp == wb + BUFFER_SIZE_BIG) {
    //     write_flush();
    // }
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

const int MAX_N = 1000000 + 5;

int N, a[MAX_N], L, K, g[MAX_N];
vector<int> b[MAX_N];

int dfs(int i, int l) {
    if (i > L) return 1;
    for (auto &bi = b[i]; bi.size(); ) {
        for (; bi.size() && a[l] >= a[bi.back()]; bi.pop_back());
        if (bi.empty() || l >= bi.back()) return 0;
        if (dfs(i + 1, bi.back())) return 1;
        bi.pop_back();
    }
    return 0;
}
int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int j = upper_bound(g, g + L + 1, a[i] = read_int()) - g;
        g[j] = a[i], L = max(L, j), b[j].push_back(i);
    }
    for (; dfs(1, 0); K ++) {
        for (int i = 1; i <= L; i ++) {
            write_int(b[i].back()), write_char(i < L ? ' ' : '\n');
            b[i].pop_back();
        }
    }
    printf("%d %d\n", K, L);
    write_flush();
    return 0;
}