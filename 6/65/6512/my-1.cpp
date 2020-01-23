#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 1000 + 5;
const f64 EPS = 1e-8;
const f64 PI = 3.1415926535897932384626433832795;

inline int fcmp(f64 a, f64 b) {
    return a + EPS < b ? -1 : a > b + EPS ? 1 : 0;
}
inline f64 angle_normalization(f64 a) {
    for (; a < 0; a += 2 * PI);
    for (; a >= 2 * PI; a -= 2 * PI);
    return a;
}

struct Vec2d {
    f64 x, y;
    
    Vec2d() : x(0), y(0) {}
    Vec2d(f64 x_, f64 y_) : x(x_), y(y_) {}
    Vec2d(const Vec2d &v) : x(v.x), y(v.y) {}

    inline Vec2d& operator = (const Vec2d &b) { x = b.x; y = b.y; return *this; }
    inline bool operator == (const Vec2d &b) const { return !fcmp(x, b.x) && !fcmp(y, b.y); }
    inline Vec2d operator + (const Vec2d &b) const { return Vec2d(x + b.x, y + b.y); }
    inline Vec2d operator - (const Vec2d &b) const { return Vec2d(x - b.x, y - b.y); }
    inline Vec2d operator * (f64 b) const { return Vec2d(x * b, y * b); }
    inline Vec2d operator / (f64 b) const { f64 bb = 1.0 /b; return Vec2d(x * bb, y * bb); }
    inline f64 operator * (const Vec2d &b) const { return x * b.y - y * b.x; }
    inline f64 operator % (const Vec2d &b) const { return x * b.x + y * b.y; }
    inline f64 length2() const { return x * x + y * y; }
    inline f64 length() const { return sqrt(x * x + y * y); }
    inline f64 angle() const { return atan2(y, x); }
    inline Vec2d direction() const { f64 b = 1.0 / length(); return Vec2d(x * b, y * b);}
    inline Vec2d normal() const { return Vec2d(-y, x); }
    static inline Vec2d unit(f64 a)  { return Vec2d(cos(a), sin(a)); }
};


int N, A, A0;
f64 ans, r[MAX_N];
Vec2d o[MAX_N];
pair<f64, int> a[MAX_N << 1];

int main() {
    scanf("%d", &N);
    map<pair<int, int>, int> OR;
    for (int i = 1; i <= N; i ++) {
        int ox, oy, r;
        scanf("%d%d%d\n", &ox, &oy, &r);
        auto o = make_pair(ox, oy);
        if (OR.count(o)) {
            OR[o] = max(OR[o], r);
        } else {
            OR[o] = r;
        }
    }
    N = 0;
    for (auto i: OR) {
        o[++ N] = Vec2d(i.first.first, i.first.second);
        r[N] = i.second;
    }
    for (int i = 1; i <= N; i ++) {
        a[1] = make_pair(0, 0);     //避免优弧
        a[2] = make_pair(PI, 0);
        a[3] = make_pair(2 * PI, 0);
        A = 3; A0 = 0;
        for (int j = 1; j <= N; j ++) {
            f64 d = (o[i] - o[j]).length();
            if (fcmp(d, r[j] - r[i]) == -1) {   //i在j里，面积贡献=0
                A = 0;
                break;
            }
            if (fcmp(d, r[i] - r[j]) != 1 || fcmp(d, r[i] + r[j]) != -1) {  //i,j不交
                continue;
            }
            //将i,j交点对o[i]的极角加入a[]数组
            f64 b0 = (o[j] - o[i]).angle();
            f64 b1 = acos((r[i] * r[i] + d * d - r[j] * r[j]) / (2 * r[i] * d));
            A0 += fcmp(b0 - b1, 0) == -1 && fcmp(b0 + b1, 0) == 1;
            a[++ A] = make_pair(angle_normalization(b0 - b1), 1);
            a[++ A] = make_pair(angle_normalization(b0 + b1), -1);
            if (fcmp(a[A].first, 0) == 0) {
                a[A].first += 2 * PI;
            }
        }
        if (A) {
            // printf("i=%d, A=%d, A0=%d\n", i, A, A0);
            sort(a + 1, a + 1 + A);
            for (int j = 1; j < A; j ++) {
                // printf("    j=%d,a[j]=(%lf,%d), a[j+1]=(%lf,%d)\n", j, a[j].first, a[j].second, a[j + 1].first, a[j + 1].second);
                if (!(A0 += a[j].second) && fcmp(a[j].first, a[j + 1].first) == -1) {   //裸露的弧
                    //月牙面积
                    f64 b = a[j + 1].first - a[j].first;
                    ans += 0.5 * r[i] * r[i] * (b - sin(b));
                    // printf("        j=%d,ans=%lf\n", j, ans);
                    //多边形有向面积
                    Vec2d c = o[i] + Vec2d::unit(a[j].first) * r[i];
                    Vec2d d = o[i] + Vec2d::unit(a[j + 1].first) * r[i];
                    ans += c * d * 0.5;
                    // printf("        j=%d,ans=%lf\n", j, ans);
                }
            }
        }
    }
    printf("%.3lf\n", ans);
    return 0;
}