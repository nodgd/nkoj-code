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

const int MAX_N = 200000 + 5;

int N, B, C;
long long ans;
struct Point {
    int x, y;
} a[MAX_N], a_[MAX_N], b[MAX_N], c[MAX_N];

bool cmp_by_x(const Point &a, const Point &b) {
    return a.x < b.x;
}
bool cmp_by_y(const Point &a, const Point &b) {
    return a.y < b.y;
}
void solve(int L, int R) {
    if (L == R) {
        return;
    }
    int Mid = L + R >> 1;
    solve(L, Mid);
    solve(Mid + 1, R);
    B = C = 0;
    for (int i = L, j = Mid + 1, k = L; k <= R; ) {
        if (i <= Mid && (j > R || a[i].y < a[j].y)) {
            for (; B && b[B].x < a[i].x; B --);
            b[++ B] = a[i];
            a_[k ++] = a[i ++];
        } else {
            for (; C && c[C].x > a[j].x; C --);
            ans += b + B - lower_bound(b + 1, b + 1 + B, c[C], cmp_by_y) + 1;
            c[++ C] = a[j];
            a_[k ++] = a[j ++];
        }
    }
    for (int i = L; i <= R; i ++) {
        a[i] = a_[i];
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int();
        a[i].y = read_int();
    }
    sort(a + 1, a + 1 + N, cmp_by_x);
    solve(1, N);
    printf("%lld\n", ans);
    return 0;
}