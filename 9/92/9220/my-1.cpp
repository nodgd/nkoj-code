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

typedef long long i64;

const int MAX_N = 1000000 + 5;

int T, N;
pair<int,int> p[MAX_N];
int ans[MAX_N];

inline pair<i64,int> dis(int i, int j) {
    int dx = p[i].first - p[j].first, dy = p[i].second - p[j].second;
    return make_pair(1ll * dx * dx + 1ll * dy * dy, j);
}

void solve(int l, int r, int jl, int jr) {
    int i = l + r >> 1;
    pair<i64,int> t(-1, 0);
    for (int j = max(i - N + 1, jl); j <= jr && j < i; j ++) {
        t = max(t, dis(i, j));
    }
    ans[i - N] = t.second <= N ? t.second : t.second - N;
    if (l < i) solve(l, i - 1, jl, t.second);
    if (i < r) solve(i + 1, r, t.second, jr);
}

int main() {
    for (T = read_int(); T --; ) {
        N = read_int();
        for (int i = 1; i <= N; i ++) {
            p[i].first = read_int();
            p[i].second = read_int();
            p[i + N] = p[i];
        }
        solve(N + 1, N + N, 1, N + N);
        for (int i = 1; i <= N; i ++) {
            write_int(ans[i]), write_char('\n');
        }
    }
    write_flush();
    return 0;
}