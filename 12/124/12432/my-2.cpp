#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const f64 PI = acos(-1);

struct Point {
    f64 x, y, z;
    Point() : x(0), y(0), z(0) {}
    Point(f64 x_, f64 y_, f64 z_) : x(x_), y(y_), z(z_) {}
    Point operator - (const Point &b) const {
        return Point(x - b.x, y - b.y, z - b.z);
    }
    Point operator * (const Point &b) const {
        return Point(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x);
    }
    f64 operator % (const Point &b) const {
        return x * b.x + y * b.y + z * b.z;
    }
};

f64 get_angle(Point O, Point A, Point B) {
    A = A - O;
    B = B - O;
    f64 t = A % B;
    t /= sqrt(A % A);
    t /= sqrt(B % B);
    return acos(t);
}

int main() {
    int T;
    for (scanf("%d", &T); T --; )  {
        f64 R, D, ans = 0;
        Point A, B;
        scanf("%lf%lf", &R, &D);
        scanf("%lf%lf%lf", &A.x, &A.y, &A.z);
        scanf("%lf%lf%lf", &B.x, &B.y, &B.z);
        f64 theta = D / R;
        f64 alpha = get_angle(Point(), A, B);

        if (theta >= PI || theta + alpha * 0.5 >= PI) {
            ans = 4 * PI * R * R;
        } else if (theta <= PI * 0.5) {
            ans = (1 - cos(theta)) * 2 * PI * R * R;
            ans += 2 * sin(theta) * alpha * R * R;
        } else {
            theta = PI - theta;
            f64 phi = alpha * 0.5;
            A = Point(0, 0, 0);
            B = Point(0, 0, 1);
            Point D(0, sin(theta), cos(theta));
            Point C(0, 0, D.z);
            Point E(0, D.z * tan(phi), D.z);
            Point F(0, E.y, E.z);
            F.x = sqrt(1 - E.y * E.y - E.z * E.z);
            Point G(-F.x, F.y, F.z);
            Point H(0, sin(phi), cos(phi));

            f64 ans2 = get_angle(C, F, G);
            f64 ans1 = (1 - cos(theta)) * ans2;
            Point n1 = (F - A) * (B - A);
            Point n2 = (F - A) * (H - A);
            ans2 += get_angle(Point(), n1, n2) * 2;
            ans2 -= PI;
            // printf("ans1=%.15lf, ans2=%.15lf\n", ans1, ans2);
            ans = 4 * PI - (ans1 - ans2) * 2;
            ans *= R * R;
        }
        printf("%.15lf\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}