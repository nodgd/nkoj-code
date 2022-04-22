#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
int h[MAX_N], hl[MAX_N], hr[MAX_N];
int f[MAX_N];

void init(int N_, vector<int> h_) {
    N = N_;
    for (int i = 1; i <= N; i ++) {
        h[i] = h_[i - 1];
    }
    h[0] = h[N + 1] = N + 1;
    for (int i = 1; i <= N; i ++) {
        for (int &j = hl[i] = i - 1; h[j] < h[i]; j = hl[j]);
    }
    for (int i = N; i >= 1; i --) {
        for (int &j = hr[i] = i + 1; h[j] < h[i]; j = hr[j]);
        if (hr[i] > N) hr[i] = 0;
    }
}
int minimum_jumps(int a, int b, int c, int d) {
    a ++, b ++, c ++, d ++;
    queue<int> q;
    for (int i = 1; i <= N; i ++) {
        f[i] = N + 1;
    }
    for (int i = a; i <= b; i ++) {
        f[i] = 0;
        q.push(i);
    }
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        if (hl[x] && f[hl[x]] > f[x] + 1) {
            f[hl[x]] = f[x] + 1;
            q.push(hl[x]);
        }
        if (hr[x] && f[hr[x]] > f[x] + 1) {
            if (c <= hr[x] && hr[x] <= d) {
                return f[x] + 1;
            }
            f[hr[x]] = f[x] + 1;
            q.push(hr[x]);
        }
    }
    return -1;
}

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
int main() {
    int N_ = read_int(), Q_ = read_int();
    vector<int> h_;
    h_.resize(N_);
    for (int i = 1; i <= N_; i ++) {
        h_[i - 1] = read_int();
    }
    init(N_, h_);
    for (int i = 1; i <= Q_; i ++) {
        int a = read_int(), b = read_int(), c = read_int(), d = read_int();
        int ans = minimum_jumps(a, b, c, d);
        printf("%d\n", ans);
    }
    return 0;
}