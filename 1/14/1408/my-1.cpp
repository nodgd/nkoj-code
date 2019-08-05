#include <cstdio>
#include <cmath>

using namespace std;

double m, n, p, a, b;

double f(double x) {
    double y = pow(m, x) + pow(n, x) - pow(p, x);
    return y > 0 ? 1 : y < 0 ? -1 : 0;
}

double solve() {
    double l = a, r = b;
    double fl = f(l), fr = f(r);
    if (fl == 0) {
        return l;
    }
    if (fr == 0) {
        return r;
    }
    if (fl * fr > 0) {
        return -1;
    }
    while (r - l > 1e-12) {
        double m = (l + r) / 2;
        double fm = f(m);
        if (fm == 0) {
            return m;
        }
        if (fl * fm < 0) {
            r = m;
            fr = fm;
        } else {
            l = m;
            fl = fm;
        }
    }
    return (l + r) / 2;
}

int main() {
    scanf("%lf%lf%lf%lf%lf", &m, &n, &p, &a, &b);
    double ans = solve();
    if (ans == -1) {
        printf("NO\n");
    } else {
        printf("%.10lf\n", ans);
    }
    return 0;
}