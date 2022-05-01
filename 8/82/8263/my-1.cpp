#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
int h[MAX_N], hr[MAX_N], p[MAX_N];
int hm[20][MAX_N], hl[MAX_N][20], fa[MAX_N][20], go[MAX_N][20];

void init(int N_, vector<int> h_) {
    N = N_;
    for (int i = 1; i <= N; i ++) {
        h[i] = h_[i - 1];
        p[h[i]] = i;
    }
    h[0] = h[N + 1] = N + 1;
    for (int i = 1; i <= N; i ++) {
        for (int &j = hl[i][0] = i - 1; h[j] < h[i]; j = hl[j][0]);
        for (int j = 1; ; j ++) {
            hl[i][j] = hl[hl[i][j - 1]][j - 1];
            if (!hl[i][j]) break;
        }
    }
    for (int i = N; i >= 1; i --) {
        for (int &j = hr[i] = i + 1; h[j] < h[i]; j = hr[j]);
        if (hr[i] > N) hr[i] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        int l = hl[i][0], r = hr[i];
        fa[i][0] = h[l] < h[r] ? l : r;
        go[i][0] = l + r - fa[i][0];
        hm[0][i] = h[i];
    }
    for (int j = 1; 1 << j <= N; j ++) {
        int *hm0 = hm[j], *hm1 = hm[j - 1], t = 1 << j - 1;
        for (int i = N - (1 << j) + 1; i >= 1; i --) {
            hm0[i] = max(hm1[i], hm1[i + t]);
        }
    }
    for (int ii = N; ii >= 1; ii --) {
        int i = p[ii];
        for (int j = 1; ; j ++) {
            fa[i][j] = fa[fa[i][j - 1]][j - 1];
            if (!fa[i][j]) break;
        }
        for (int j = 1; ; j ++) {
            go[i][j] = go[go[i][j - 1]][j - 1];
            if (!go[i][j]) break;
        }
    }
}
int get_max(int l, int r) {
    if (l > r) return 0;
    int i = 31 - __builtin_clz(r - l + 1);
    return max(hm[i][l], hm[i][r - (1 << i) + 1]);
}
int minimum_jumps(int a, int b, int c, int d) {
    a ++, b ++, c ++, d ++;
    int m2 = get_max(b + 1, c - 1);
    int m3 = get_max(c, d);
    if (m2 > m3) return -1;
    int k = b;
    for (int j = 18; j >= 0; j --) {
        if (hl[k][j] >= a && h[hl[k][j]] < m3) {
            k = hl[k][j];
        }
    }
    if (h[k] > m3) return -1;
    if (h[k] > m2) return 1;
    int ans = 0;
    for (int j = 18; j >= 0; j --) {
        if (h[go[k][j]] <= m2) {
            ans += 1 << j;
            k = go[k][j];
        }
    }
    if (h[k] == m2) return ans + 1;
    if (h[go[k][0]] <= m3) {
        ans += 1;
        k = go[k][0];
    }
    for (int j = 18; j >= 0; j --) {
        if (h[fa[k][j]] <= m2) {
            ans += 1 << j;
            k = fa[k][j];
        }
    }
    ans += k < c;
    return ans;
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