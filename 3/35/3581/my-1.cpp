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

const int MAX_N = 500000 + 5;
const int MAX_LOG = 20;

int N, K, L, R;
int lg2[MAX_N];
int f[MAX_LOG][MAX_N];
int fp[MAX_LOG][MAX_N];
long long ans;

struct HeapNode {
    int l, r, s, rl, rr;
    HeapNode(int l_, int rl_, int rr_) {
        l = l_;
        rl = rl_;
        rr = rr_;
        int j = lg2[rr - rl + 1];
        if (f[j][rl] >= f[j][rr - (1 << j) + 1]) {
            r = fp[j][rl];
            s = f[j][rl] - f[0][l - 1];
        } else {
            r = fp[j][rr - (1 << j) + 1];
            s = f[j][rr - (1 << j) + 1] - f[0][l - 1];
        }
    }
    inline bool operator < (const HeapNode &t) const {
        return s < t.s;
    }
};

int main() {
    N = read_int();
    K = read_int();
    L = read_int();
    R = read_int();
    for (int i = 1; i <= N; i ++) {
        int a = read_int();
        f[0][i] = f[0][i - 1] + a;
        fp[0][i] = i;
    }
    for (int i = 2; i <= N; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int j = 1; j <= lg2[N]; j ++) {
        auto fj = f[j];
        auto fj1 = f[j - 1];
        auto fpj = fp[j];
        auto fpj1 = fp[j - 1];
        for (int i = 1; i + (1 << j) - 1 <= N; i ++) {
            if (fj1[i] >= fj1[i + (1 << j - 1)]) {
                fj[i] = fj1[i];
                fpj[i] = fpj1[i];
            } else {
                fj[i] = fj1[i + (1 << j - 1)];
                fpj[i] = fpj1[i + (1 << j - 1)];
            }
        }
    }
    priority_queue<HeapNode> pq;
    for (int i = 1; i <= N - L + 1; i ++) {
        pq.push(HeapNode(i, i + L - 1, min(i + R - 1, N)));
    }
    for (int i = 1; i <= K; i ++) {
        HeapNode node = pq.top();
        pq.pop();
        ans += node.s;
        if (node.rl < node.r) {
            pq.push(HeapNode(node.l, node.rl, node.r - 1));
        }
        if (node.r < node.rr) {
            pq.push(HeapNode(node.l, node.r + 1, node.rr));
        }
    }
    printf("%lld\n", ans);
    return 0;
}