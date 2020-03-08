#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 100000 + 5;
const int MAX_V = 200000 + 5;
const int MAX_E = 800000 + 5;
const f64 EPS = 1e-12;

int N, M, E;
int fath[MAX_V];

struct Vec2d {
    f64 x, y;
    Vec2d(f64 x_ = 0, f64 y_ = 0) : x(x_), y(y_) {}
    inline Vec2d operator + (const Vec2d &b) const {
        return Vec2d(x + b.x, y + b.y);
    }
    inline Vec2d operator * (f64 b) const {
        return Vec2d(x * b, y * b);
    }
    inline bool operator < (const Vec2d &b) const {
        return x < b.x || (x == b.x && y < b.y);
    }
    inline bool operator == (const Vec2d &b) const {
        return abs(x - b.x) < EPS && abs(y - b.y) < EPS;
    }
    inline friend f64 dist2(const Vec2d &a, const Vec2d &b) {
        return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
    }
} a[MAX_N], b[MAX_N];

struct Edge {
    int x, y;
    f64 z2;
    inline bool operator < (const Edge &b) const {
        return z2 < b.z2;
    }
} e[MAX_E];

inline void add_edge(int x, int y, f64 z2) {
    e[++ E].x = x;
    e[E].y = y;
    e[E].z2 = z2;
}

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    scanf("%d%d", &N, &M);
    Vec2d A, B, C, D;
    scanf("%lf%lf%lf%lf", &A.x, &A.y, &B.x, &B.y);
    scanf("%lf%lf%lf%lf", &C.x, &C.y, &D.x, &D.y);
    for (int i = 1; i <= N; i ++) {
        f64 t;
        scanf("%lf", &t);
        a[i] = A * t + B * (1 - t);
    }
    for (int j = 1; j <= M; j ++) {
        f64 t;
        scanf("%lf", &t);
        b[j] = C * t + D * (1 - t);
    }
    sort(a + 1, a + 1 + N);
    sort(b + 1, b + 1 + M);
    N = unique(a + 1, a + 1 + N) - a - 1;
    M = unique(b + 1, b + 1 + M) - b - 1;
    for (int i = 1; i < N; i ++) {
        add_edge(i, i + 1, dist2(a[i], a[i + 1]));
    }
    for (int j = 1; j < M; j ++) {
        add_edge(j + N, j + N + 1, dist2(b[j], b[j + 1]));
    }
    for (int i = 1, j = 1; i <= N; i ++) {
        f64 d0 = dist2(a[i], b[j - 1]);
        f64 d1 = dist2(a[i], b[j]);
        f64 d2 = dist2(a[i], b[j + 1]);
        for (; j < M && d1 > d2; d0 = d1, d1 = d2, d2 = dist2(a[i], b[++ j + 1]));
        for (; j > 1 && d1 > d0; d2 = d1, d1 = d0, d0 = dist2(a[i], b[-- j - 1]));
        if (j > 1) {
            add_edge(i, j - 1 + N, d0);
        }
        add_edge(i, j + N, d1);
        if (j < M) {
            add_edge(i, j + 1 + N, d2);
        }
    }
    for (int j = 1, i = 1; j <= M; j ++) {
        f64 d0 = dist2(b[j], a[i - 1]);
        f64 d1 = dist2(b[j], a[i]);
        f64 d2 = dist2(b[j], a[i + 1]);
        for (; i < N && d1 > d2; d0 = d1, d1 = d2, d2 = dist2(b[j], a[++ i + 1]));
        for (; i > 1 && d1 > d0; d2 = d1, d1 = d0, d0 = dist2(b[j], a[-- i - 1]));
        if (i > 1) {
            add_edge(j + N, i - 1, d0);
        }
        add_edge(j + N, i, d1);
        if (i < N) {
            add_edge(j + N, i + 1, d2);
        }
    }
    sort(e + 1, e + 1 + E);
    f64 ans = 0;
    for (int i = 1; i <= N + M; i ++) {
        fath[i] = i;
    }
    for (int j = 1, i = 1; j <= E && i < N + M; j ++) {
        int x = get_fath(e[j].x);
        int y = get_fath(e[j].y);
        if (x != y) {
            fath[x] = y;
            ans += sqrt(e[j].z2);
            i ++;
        }
    }
    printf("%.3lf\n", ans);
    return 0;
}