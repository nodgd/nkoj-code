#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const f64 PI = acos(-1);
const int S = 1000;

f64 v_dot(const f64 a[3], const f64 b[3]) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

int main() {
    int T;
    for (scanf("%d", &T); T --; )  {
        f64 R, D, A[3], B[3], ans = 0;
        scanf("%lf%lf", &R, &D);
        scanf("%lf%lf%lf", &A[0], &A[1], &A[2]);
        scanf("%lf%lf%lf", &B[0], &B[1], &B[2]);
        f64 theta = D / R;
        f64 alpha = v_dot(A, B);
        alpha /= sqrt(v_dot(A, A));
        alpha /= sqrt(v_dot(B, B));
        alpha = acos(alpha);

        if (theta >= PI || theta + alpha * 0.5 >= PI) {
            ans = 4 * PI * R * R;
        } else if (theta <= PI * 0.5) {
            ans = (1 - cos(theta)) * 2 * PI * R * R;
            ans += 2 * sin(theta) * alpha * R * R;
        } else {
            theta = PI - theta;
            alpha *= 0.5;
            f64 cos_theta = cos(theta);
            f64 d_phi = (theta - alpha) / S;
            for (int i = 1; i < S * 2; i += 2) {
                f64 phi = (alpha * (S * 2 - i) + theta * i) / (S * 2);
                f64 t = cos_theta / cos(phi);
                ans += sqrt(1 - t * t) * d_phi;
            }
            ans = 4 * PI - ans * 4;
            ans *= R * R;
        }
        printf("%.15lf\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}