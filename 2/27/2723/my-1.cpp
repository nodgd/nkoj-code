#include <cstdio>

using namespace std;

const int MAX_N = 10000 + 5;
const double FRAC1_3 = 1.0 / 3;

int N;
double a[MAX_N], b[MAX_N], c[MAX_N];

double f(double x) {
    double ans = -1e100;
    for (int i = 1; i <= N; i ++) {
        double t = (a[i] * x + b[i]) * x + c[i];
        ans = ans < t ? t : ans;
    }
    return ans;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T --) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%lf%lf%lf", &a[i], &b[i], &c[i]);
        }
        double l = 0, r = 1000;
        while (r - l > 1e-10) {
            double md = (r - l) * FRAC1_3;
            double m1 = l + md, m2 = r - md;
            if (f(m1) < f(m2)) {
                r = m2;
            } else {
                l = m1;
            }
        }
        printf("%.4lf\n", f((l + r) * 0.5));
    }
    return 0;
}