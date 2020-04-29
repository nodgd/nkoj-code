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

typedef double f64;

const int MAX_N = 100000 + 5;
const f64 PI = 3.1415926535897932384626433832795;

struct Point {
    int x, y;
    bool operator < (const Point &p) const {
        return x < p.x;
    }
};
struct Operation {
    int ty, id;
};

int N, Q, Q1;
Point a[MAX_N];
Operation q[MAX_N << 1], q_[MAX_N << 1];
f64 ans[MAX_N][2];
int n, c[MAX_N];

template<typename Ty> inline void umin(Ty &a, const Ty b) {
    a = a < b ? a : b;
}
inline long long cross(const Point &a, const Point &b, const Point &c) {
    return 1ll * (b.x - a.x) * (c.y - a.y) - 1ll * (c.x - a.x) * (b.y - a.y);
}
void convex_push(int id, int dir) {
    for (; n >= 2 && cross(a[c[n - 1]], a[c[n]], a[id]) * dir >= 0; n --);
    c[++ n] = id;
}
f64 convex_query(int id, int dir) {
    if (n == 0) {
        return 4;
    }
    int l = 1, r = n;
    while (l < r) {
        int mid = l + r >> 1;
        if (cross(a[c[mid]], a[c[mid + 1]], a[id]) * dir >= 0) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    return atan2(a[id].x - a[c[l]].x, a[c[l]].y - a[id].y) * dir;
}

void solve(int L, int R) {
    if (L == R) {
        return;
    }
    int Mid = L + R >> 1;
    solve(L, Mid);
    solve(Mid + 1, R);
    n = 0;
    for (int i = L, j = Mid + 1; i <= Mid || j <= R; ) {
        if (i <= Mid && (j > R || q[i].id <= q[j].id)) {
            if (q[i].ty > 0) {
                umin(ans[q[i].ty][0], convex_query(q[i].id, 1));
            }
            i ++;
        } else {
            if (q[j].ty == 0) {
                convex_push(q[j].id, 1);
            }
            j ++;
        }
    }
    n = 0;
    for (int i = Mid, j = R; i >= L || j > Mid; ) {
        if (i >= L && (j == Mid || q[i].id >= q[j].id)) {
            if (q[i].ty > 0) {
                umin(ans[q[i].ty][1], convex_query(q[i].id, -1));
            }
            i --;
        } else {
            if (q[j].ty == 0) {
                convex_push(q[j].id, -1);
            }
            j --;
        }
    }
    for (int i = L, j = Mid + 1, k = L; k <= R; ) {
        if (i <= Mid && (j > R || q[i].id <= q[j].id)) {
            q_[k ++] = q[i ++];
        } else {
            q_[k ++] = q[j ++];
        }
    }
    for (int i = L; i <= R; i ++) {
        q[i] = q_[i];
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int();
        a[i].y = read_int();
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= Q; i ++) {
        q[i].ty = read_int();
        q[i].id = read_int();
        if (q[i].ty == 1) {
            q[i].ty = ++ Q1;
            ans[Q1][0] = PI;
            ans[Q1][1] = PI;
        } else {
            c[q[i].id] = 1;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (!c[i]) {
            c[i] = 1;
            q[++ Q].id = i;
        }
    }
    solve(1, Q);
    for (int i = 1; i <= Q1; i ++) {
        printf("%.6lf\n", ans[i][0] + ans[i][1]);
    }
    return 0;
}