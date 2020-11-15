#include <bits/stdc++.h>

using namespace std;

const double PI = acos(-1);
const double g = 9.8;
const double inv_3 = 1.0 / 3;
const double inv_g = 1.0 / g;

int T;
double h, v, m;

double get_l(double k) {
    double vy = v * sin(k);
    double t = (vy + sqrt(vy * vy + 2 * g * h)) * inv_g;
    return v * t * cos(k);
}

int main() {
    scanf("%d", &T);
    while (T --) {
        scanf("%lf%lf%lf", &h, &v, &m);
        double kl = 0, kr = PI * 0.5;
        while (kr - kl > 1e-8) {
            double km1 = (kl + kl + kr) * inv_3;
            double km2 = (kl + kr + kr) * inv_3;
            double l1 = get_l(km1);
            double l2 = get_l(km2);
            if (l1 < l2) {
                kl = km1;
            } else {
                kr = km2;
            }
        }
        kl = (kl + kr) * 0.5;
        kr = get_l(kl);
        printf("%.2lf %.2lf\n", kl, kr);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}