#include <cstdio>

using namespace std;

double H, h, D;

double f(double x) {
    return x + D * (h - x) / (H - x);
}

int main() {
    scanf("%lf%lf%lf", &H, &h, &D);
    double l = 0, r = h;
    while (r - l > 1e-6) {
        double m1 = (2 * l + r) / 3;
        double m2 = (l + 2 * r) / 3;
        if (f(m1) < f(m2)) {
            l = m1;
        } else {
            r = m2;
        }
    }
    double ans = f((l + r) * 0.5);
    //ans = ans < h ? h : ans;
    //ans = ans < D * h / H ? D * h / H : ans;
    printf("%.3lf\n", ans);
    return 0;
}