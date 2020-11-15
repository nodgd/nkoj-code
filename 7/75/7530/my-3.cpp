#include <bits/stdc++.h>

using namespace std;

const double g = 9.8;

int T;
double h, v, m;

int main() {
    scanf("%d", &T);
    while (T --) {
        scanf("%lf%lf%lf", &h, &v, &m);
        double t2 = 2 * (g * h + v * v) / (g * g);
        double L = sqrt(-0.25 * g * g * t2 * t2 + (g * h + v * v) * t2 - h * h);
        double theta = acos(L / (v * sqrt(t2)));
        printf("%.2lf %.2lf\n", theta, L);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}