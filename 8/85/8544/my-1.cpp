#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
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
inline void write_int(i64 x) {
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

const int MAX_N = 1500 + 5;

int N, M, K;
int a[MAX_N][MAX_N];
int lc[MAX_N], c[MAX_N], p[MAX_N];
long long ans;

struct Node {
    int i, j, v;
    Node() {}
    Node(int i_, int j_, int v_) : i(i_), j(j_), v(v_) {}
    bool operator < (const Node &t) const {
        return v < t.v;
    }
};
priority_queue<Node> pq;

int main() {
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            a[i][j] = read_int();
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < K; j ++) {
            ans -= a[i][j];
        }
        pq.push(Node(i, K - 1, a[i][K - 1] + a[i][M - 1]));
        lc[i] = K;
    }
    for (int i = 1; i <= N * K >> 1; i ++) {
        Node t = pq.top();
        pq.pop();
        ans += t.v;
        lc[t.i] = t.j;
        if (t.j --) {
            pq.push(Node(t.i, t.j, a[t.i][t.j] + a[t.i][M - K + t.j]));
        }
    }
    for (int i = 0; i < N; i ++) {
        p[i] = i, c[i] = 0;
        for (int j = 0; j < M; j ++) {
            a[i][j] = -1;
        }
    }
    for (int k = 0, n = N >> 1; k < K; k ++) {
        nth_element(p, p + n, p + N, [] (int i, int j) {
            return lc[i] - c[i] < lc[j] - c[j];
        });
        for (int i = 0; i < n; i ++) {
            a[p[i]][M - k - 1 + c[p[i]]] = k;
            a[p[i + n]][c[p[i + n]] ++] = k;
        }
    }
    write_int(ans), write_char('\n');
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            write_int(a[i][j]), write_char(j + 1 < M ? ' ' : '\n');
        }
    }
    write_flush();
    return 0;
}