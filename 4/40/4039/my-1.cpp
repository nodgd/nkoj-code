#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1000 + 5;

struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int x_, int y_) : x(x_), y(y_) {}
    inline void read() { scanf("%d%d", &x, &y); }
};
inline Point operator + (const Point &a, const Point &b) {
    return Point(a.x + b.x, a.y + b.y);
}
inline Point operator - (const Point &a, const Point &b) {
    return Point(a.x - b.x, a.y - b.y);
}
inline Point operator * (const Point &a, int b) {
    return Point(a.x * b, a.y * b);
}
inline i64 operator * (const Point &a, const Point &b) {
    return 1ll * a.x * b.y - 1ll * a.y * b.x;
}
inline i64 operator % (const Point &a, const Point &b) {
    return 1ll * a.x * b.x + 1ll * a.y + b.y;
}
inline bool cmp_by_xy(const Point &a, const Point &b) {
    return a.x < b.x || a.x == b.x && a.y < b.y;
}

int A, B, ans;
Point a[MAX_N], b[MAX_N][3];
int na, ai[MAX_N], nb, bi[MAX_N << 1];
int nh, h[MAX_N], ph[MAX_N];
char ans_[MAX_N][MAX_N];

inline bool cmp_by_a_arg(int i, int j) {
    return a[i] * a[j] > 0;
}
inline bool cmp_by_b_arg(int i, int j) {
    i64 t = b[i >> 2][i & 2] * b[j >> 2][j & 2];
    return t != 0 ? t > 0 : (i & 2) < (j & 2);
}
inline bool cmp_event(int i, int j) {
    i64 t = b[j >> 2][j & 2] * a[i];
    return t > 0 || t == 0 && (~j & 2);
}
inline bool cmp_look(int i, int j) {
    return (b[j][2] - b[j][0]) * (a[i] - b[j][0]) > 0;
}
inline bool cmp_by_dis(int i, int j) {
    if (b[i][0] * b[j][0] > 0) {
        return (b[i][2] - b[i][0]) * (b[j][0] - b[i][0]) < 0;
    } else {
        return (b[i][0] - b[j][0]) * (b[j][2] - b[j][0]) < 0;
    }
}
void heap_shift_down(int i) {
    int j = i << 1, t = h[i];
    for (; j <= nh; i = j, j = i << 1) {
        j += j < nh && cmp_by_dis(h[j + 1], h[j]);
        if (!cmp_by_dis(h[j], t)) break;
        ph[h[i] = h[j]] = i;
    }
    ph[h[i] = t] = i;
}
void heap_shift_up(int i) {
    int j = i >> 1, t = h[i];
    for (; j >= 1; i = j, j = i >> 1) {
        if (!cmp_by_dis(t, h[j])) break;
        ph[h[i] = h[j]] = i;
    }
    ph[h[i] = t] = i;
}
void heap_insert(int i) {
    h[ph[i] = ++ nh] = i;
    heap_shift_up(ph[i]);
}
void heap_erase(int i) {
    int p = ph[i];
    if (!p) return;
    h[p] = h[nh --], ph[i] = 0;
    if (p > nh) return;
    heap_shift_up(p);
    heap_shift_down(p);
}
void heap_build() {
    for (int i = 1; i <= nh; i ++) ph[h[i]] = i;
    for (int i = nh >> 1; i >= 1; i --) heap_shift_down(i);
}
void heap_clear() {
    for (int i = 1; i <= nh; i ++) ph[h[i]] = 0;
    nh = 0;
}

int main() {
    scanf("%d%d", &A, &B);
    for (int i = 1; i <= A; i ++) a[i].read();
    for (int i = 1; i <= B; i ++) b[i][0].read(), b[i][1].read(), b[i][2].read();
    for (int k = 1; k <= A; k ++) {
        Point I = a[k];
        for (int i = 1; i <= A; i ++) if (cmp_by_xy(I, a[i])) ai[++ na] = i;
        for (int i = 1; i <= A; i ++) a[i] = a[i] - I;
        sort(ai + 1, ai + 1 + na, cmp_by_a_arg);
        for (int i = 1; i <= B; i ++) {
            for (int j = 0; j < 3; j ++) b[i][j] = b[i][j] - I;
            if (b[i][0] * b[i][1] < 0) swap(b[i][0], b[i][1]);
            if (b[i][1] * b[i][2] < 0) swap(b[i][1], b[i][2]);
            if (b[i][0] * b[i][1] < 0) swap(b[i][0], b[i][1]);
            bool f0 = cmp_by_xy(a[k], b[i][0]);
            bool f1 = cmp_by_xy(a[k], b[i][2]);
            if (f0) bi[++ nb] = i << 2;
            if (f1) bi[++ nb] = i << 2 | 2;
            if (!f0 && f1) h[++ nh] = i;
        }
        sort(bi + 1, bi + 1 + nb, cmp_by_b_arg);
        heap_build();
        for (int i = 1, j = 1; i <= na; i ++) {
            for (; j <= nb && cmp_event(ai[i], bi[j]); j ++) {
                ~bi[j] & 2 ? heap_insert(bi[j] >> 2) : heap_erase(bi[j] >> 2);
            }
            ans += !nh || cmp_look(ai[i], h[1]);
            ans_[k][ai[i]] = ans_[ai[i]][k] = '0' + (!nh || cmp_look(ai[i], h[1]));
        }
        heap_clear(), na = nb = 0;
    }
    printf("%d\n", ans);
    return 0;
}