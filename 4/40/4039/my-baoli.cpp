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

int check_intersect(const Point &a, const Point &b, const Point &c, const Point &d) {
    if (max(a.x, b.x) < min(c.x, d.x)) return 0;
    if (max(c.x, d.x) < min(a.x, b.x)) return 0;
    if (max(a.y, b.y) < min(c.y, d.y)) return 0;
    if (max(c.y, d.y) < min(a.y, b.y)) return 0;
    i64 ta = (c - a) * (d - a), tb = (c - b) * (d - b);
    ta = ta > 0 ? 1 : ta < 0 ? -1 : 0;
    tb = tb > 0 ? 1 : tb < 0 ? -1 : 0;
    if (ta * tb > 0) return 0;
    i64 tc = (a - c) * (b - c), td = (a - d) * (b - d);
    tc = tc > 0 ? 1 : tc < 0 ? -1 : 0;
    td = td > 0 ? 1 : td < 0 ? -1 : 0;
    if (tc * td > 0) return 0;
    return 1;
}


int A, B, ans;
Point a[MAX_N], b[MAX_N][3];
char ans_[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &A, &B);
    for (int i = 1; i <= A; i ++) a[i].read();
    for (int i = 1; i <= B; i ++) b[i][0].read(), b[i][1].read(), b[i][2].read();
    for (int i = 1; i <= A; i ++) {
        for (int j = i + 1; j <= A; j ++) {
            bool ok = 0;
            for (int k = 1; k <= B && !ok; k ++) {
                ok += check_intersect(a[i], a[j], b[k][0], b[k][1])
                    | check_intersect(a[i], a[j], b[k][0], b[k][2])
                    | check_intersect(a[i], a[j], b[k][1], b[k][2]);
            }
            ans += !ok;
            ans_[i][j] = ans_[j][i] = '0' + !ok;
        } 
    }
    printf("%d\n", ans);
    for (int i = 1; i <= A; i ++) {
        ans_[i][i] = '_';
        printf("%s\n", ans_[i] + 1);
    }
    return 0;
}