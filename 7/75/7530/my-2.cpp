#include <bits/stdc++.h>

using namespace std;

const double PI = acos(-1);
const double g = 9.8;
const double inv_3 = 1.0 / 3;
const double inv_g = 1.0 / g;

int T;
double h, v, m;

double get_l2(double s) {
    double vy = v * s;
    double t = (vy + sqrt(vy * vy + 2 * g * h)) * inv_g;
    return v * v * t * t * (1 - s * s);
}

int main() {
    scanf("%d", &T);
    while (T --) {
        scanf("%lf%lf%lf", &h, &v, &m);
        double sl = 0, sr = 1;
        while (sr - sl > 1e-8) {
            double sm1 = (sl + sl + sr) * inv_3;
            double sm2 = (sl + sr + sr) * inv_3;
            double L1 = get_l2(sm1);
            double L2 = get_l2(sm2);
            if (L1 < L2) {
                sl = sm1;
            } else {
                sr = sm2;
            }
        }
        sl = (sl + sr) * 0.5;
        double a = asin(sl);
        double L = sqrt(get_l2(sl));
        printf("%.2lf %.2lf\n", a, L);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}