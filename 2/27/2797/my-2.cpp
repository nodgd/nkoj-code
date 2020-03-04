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

typedef long long i64;

const int MAX_N = 100000 + 5;

int N;
i64 ans;
struct Vec2d {
    int x, y;
} v[MAX_N], v_[MAX_N];

inline bool cmp_by_x(const Vec2d &a, const Vec2d &b) {
    return a.x < b.x;
}

void solve(int l, int r) {
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    int xmid = v[mid + 1].x;
    solve(l, mid);
    solve(mid + 1, r);
    i64 cnt = 0, cnt_mid = 0, sum = 0, sum_mid = 0;
    for (int i = l, j = mid + 1, k = l; i <= mid || j <= r; ) {
        if (i <= mid && (j > r || v[i].y < v[j].y)) {
            if (v[i].x == xmid) {
                cnt_mid ++;
                sum_mid += v[i].x + v[i].y;
            } else {
                cnt ++;
                sum += v[i].x + v[i].y;
            }
            v_[k ++] = v[i ++];
        } else {
            if (v[j].x == xmid) {
                ans += cnt * (v[j].x + v[j].y) - sum;
            } else {
                ans += (cnt + cnt_mid) * (v[j].x + v[j].y) - (sum + sum_mid);
            }
            v_[k ++] = v[j ++];
        }
    }
    for (int i = l; i <= r; i ++) {
        v[i] = v_[i];
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        v[i].x = read_int();
        v[i].y = read_int();
    }
    sort(v + 1, v + 1 + N, cmp_by_x);
    solve(1, N);
    printf("%lld\n", ans);
    return 0;
}