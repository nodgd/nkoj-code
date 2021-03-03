#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const f64 PI = 3.1415926535897932384626433832795;

struct Point {
    f64 x, y;
    Point(f64 x_ = 0, f64 y_ = 0) : x(x_), y(y_) {}
    inline Point operator + (const Point &b) const {
        return Point(x + b.x, y + b.y);
    }
    inline Point operator - (const Point &b) const {
        return Point(x - b.x, y - b.y);
    }
    inline Point operator * (f64 b) const {
        return Point(x * b, y * b);
    }
    inline f64 operator * (const Point &b) const {
        return x * b.y - y * b.x;
    }
    inline f64 operator % (const Point &b) const {
        return x * b.x + y * b.y;
    }
    inline f64 length() const {
        return sqrt(x * x + y * y);
    }
};

f64 R, ans;
f64 get_angle(Point A, Point B) {
    f64 t = atan2(B.y, B.x) - atan2(A.y, A.x);
    t += t <= -PI ? PI * 2 : 0;
    t -= t > PI ? PI * 2 : 0;
    return t;
}
void interp(Point A, Point B) {
    f64 la = A.length();
    f64 lb = B.length();
    if (la == 0 || lb == 0) {
    } else if (la <= R && lb <= R) {
        ans += A * B * 0.5;
    } else {
        f64 l = (A - B).length();
        f64 h = A * B / l;
        if (abs(h) >= R) {
            ans += R * R * get_angle(A, B) * 0.5;
        } else {
            Point A1 = A * (R / la);
            Point B1 = B * (R / lb);
            if (h < R) {
                Point H(B.y - A.y, A.x - B.x);
                H = H * (h / H.length());
                Point T = A - B;
                T = T * (sqrt(R * R - h * h) / T.length());
                Point A2 = H + T, B2 = H - T;
                if (la <= R) {
                    ans += A * B2 * 0.5;
                    ans += R * R * get_angle(B2, B1) * 0.5;
                } else if (lb <= R) {
                    ans += R * R * get_angle(A1, A2) * 0.5;
                    ans += A2 * B * 0.5;
                } else if ((A - H) % (B - H) >= 0) {
                    ans += R * R * get_angle(A, B) * 0.5;
                } else {
                    ans += R * R * get_angle(A1, A2) * 0.5;
                    ans += A2 * B2 * 0.5;
                    ans += R * R * get_angle(B2, B1) * 0.5;
                }
            }
        }
    }
}
int main() {
    Point O, A, B, C, D;
    scanf("%lf%lf%lf", &O.x, &O.y, &R);
    scanf("%lf%lf%lf%lf", &A.x, &A.y, &C.x, &C.y);
    A.x -= O.x, C.x -= O.x;
    A.y -= O.y, C.y -= O.y;
    if (A.x > C.x) swap(A.x, C.x);
    if (A.y > C.y) swap(A.y, C.y);
    B = Point(C.x, A.y);
    D = Point(A.x, C.y);
    interp(A, B);
    interp(B, C);
    interp(C, D);
    interp(D, A);
    printf("%.12lf\n", ans);
    return 0;
}