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

typedef long long i64;

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;

struct Vec {
    int x, y;
    Vec() { x = y = 0; }
    Vec(int x_, int y_) { x = x_; y = y_; }
    Vec operator + (const Vec &b) const { return Vec(x + b.x, y + b.y); }
    Vec operator - (const Vec &b) const { return Vec(x - b.x, y - b.y); }
    i64 operator * (const Vec &b) const { return 1ll * x * b.y - 1ll * b.x * y; }
    i64 operator % (const Vec &b) const { return 1ll * x * b.x + 1ll * y * b.y; }
    bool operator < (const Vec &b) const { return y > b.y || y == b.y && x < b.x; }
};

int M, N, Q;
Vec a[MAX_N], q[MAX_N];
int atl[MAX_N], atr[MAX_N];
int ai[MAX_N], qi[MAX_N], qi_[MAX_N];
int n, c[MAX_N];
i64 ans[MAX_N];
vector<int> seg[MAX_SEG];

bool cmp_by_a(int i, int j) {
    return a[i] < a[j];
}
i64 cross(int i, int j, int k) {
    return (a[j] - a[i]) * (a[k] - a[i]);
}

void segment_insert(int i, int l, int r, int k) {
    if (atl[k] <= l && r <= atr[k]) {
        seg[i].push_back(k);
        return;
    }
    int mid = l + r >> 1;
    if (atl[k] <= mid) {
        segment_insert(i << 1, l, mid, k);
    }
    if (mid + 1 <= atr[k]) {
        segment_insert(i << 1 | 1, mid + 1, r, k);
    }
}
void segment_solve(int i, int l, int r) {
    if (l < r) {
        int mid = l + r >> 1;
        segment_solve(i << 1, l, mid);
        segment_solve(i << 1 | 1, mid + 1, r);
        for (int i = l, j = mid + 1, k = l; k <= r;) {
            if (i <= mid && (j > r || q[qi[i]] * q[qi[j]] <= 0)) {
                qi_[k ++] = qi[i ++];
            } else {
                qi_[k ++] = qi[j ++];
            }
        }
        for (int i = l; i <= r; i ++) {
            qi[i] = qi_[i];
        }
    }
    n = 0;
    for (int k: seg[i]) {
        for (; n >= 2 && cross(c[n - 1], c[n], k) >= 0; n --);
        if (a[c[n]].x <= a[k].x) {
            c[++ n] = k;
        }
    }
    for (int j = r; j >= l; j --) {
        int k = qi[j];
        for (; n >= 2 && (a[c[n - 1]] - a[c[n]]) % q[k] >= 0; n --);
        ans[k] = max(ans[k], a[c[n]] % q[k]);
    }
}

int main() {
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 1) {
            N ++;
            a[N].x = read_int();
            a[N].y = read_int();
            atl[N] = Q + 1;
            atr[N] = -1;
            ai[N] = N;
        } else if (op == 2) {
            int k = read_int();
            atr[k] = Q;
        } else {
            Q ++;
            q[Q].x = read_int();
            q[Q].y = read_int();
            qi[Q] = Q;
            ans[Q] = 0;
        }
    }
    sort(ai + 1, ai + 1 + N, cmp_by_a);
    for (int i = 1; i <= N; i ++) {
        int k = ai[i];
        atr[k] = atr[k] >= 0 ? atr[k] : Q;
        if (atl[k] <= atr[k]) {
            segment_insert(1, 1, Q, k);
        }
    }
    segment_solve(1, 1, Q);
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}