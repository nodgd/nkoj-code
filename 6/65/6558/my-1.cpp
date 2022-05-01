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

const int MAX_N = 50000 + 5;
const int MAX_Q = 200000 + 5;
const int MAX_K = 20 + 5;
const int P = 1000000007;

int N, K, Q;
int a[MAX_N], ans[MAX_Q];
struct Query {
    int l, r, id;
};
int s[MAX_K][MAX_K], fl[MAX_N][MAX_K], fr[MAX_N][MAX_K];

void solve(int l, int r, vector<Query> &q) {
    if (q.empty()) return;
    if (l == r) {
        for (Query &p: q) {
            ans[p.id] = 2;
        }
        return;
    }
    int m = l + r >> 1;
    for (int x = 1; x <= K; x ++) {
        for (int y = x; y <= K; y ++) {
            s[x][y] = 0;
        }
    }
    for (int i = m + 1; i <= r; i ++) {
        int z = a[i];
        for (int x = 1; x <= z; x ++) {
            long long t = s[x][z] + (x == z);
            for (int y = z; y >= x; y --) {
                t += s[x][y];
            }
            s[x][z] = t % P;
        }
        for (int x = 1; x <= K; x ++) {
            long long t = 0;
            for (int y = x; y <= K; y ++) {
                t += s[x][y];
            }
            fr[i][x] = t % P;
        }
    }
    for (int x = 1; x <= K; x ++) {
        for (int y = 1; y <= x; y ++) {
            s[x][y] = 0;
        }
    }
    for (int i = m; i >= l; i --) {
        int z = a[i];
        for (int x = K; x >= z; x --) {
            long long t = s[x][z] + (x == z);
            for (int y = x; y >= z; y --) {
                t += s[x][y];
            }
            s[x][z] = t % P;
        }
        long long t = 0;
        for (int x = 1; x <= K; x ++) {
            for (int y = x; y >= 1; y --) {
                t += s[x][y];
            }
            fl[i][x] = t % P;
        }
    }
    vector<Query> ql, qr;
    for (Query &p: q) {
        if (p.r <= m) ql.push_back(p);
        if (p.l > m) qr.push_back(p);
        if (p.l <= m && m < p.r) {
            long long t = fl[p.l][K] + 1;
            for (int x = 1; x <= K; x ++) {
                t = (t + (fl[p.l][x] + 1ll) * fr[p.r][x]) % P;
            }
            ans[p.id] = t;
        }
    }
    solve(l, m, ql);
    solve(m + 1, r, qr);
}

int main() {
    N = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    Q = read_int();
    vector<Query> q;
    for (int i = 1; i <= Q; i ++) {
        int l = read_int(), r = read_int();
        q.push_back((Query){l, r, i});
    }
    solve(1, N, q);
    for (int i = 1; i <= Q; i ++) {
        write_int(ans[i]), write_char('\n');
    }
    write_flush();
    return 0;
}