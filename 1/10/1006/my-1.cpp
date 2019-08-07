#include <cstdio>

const int MAX_N = 1000 + 5;
const double INF_D = 1e100;

double W;
double L;
int n;
double cw[MAX_N];
double cs[MAX_N];
double f[MAX_N];

int main () {
    scanf("%lf%lf%d", &W, &L, &n);
    for (int i = 1; i <= n; i ++) {
        scanf("%lf%lf", &cw[i], &cs[i]);
    }
    for (int i = 1; i <= n; i ++) {
        f[i] = INF_D;
        double sumW = cw[i];
        double minS = cs[i];
        for (int j = i - 1; j >= 0 && sumW <= W; j --) {
            double tmp = f[j] + L / minS;
            if (f[i] > tmp) {
                f[i] = tmp;
            }
            sumW += cw[j];
            if (minS > cs[j]) {
                minS = cs[j];
            }
        }
    }
    printf("%.1lf\n", f[n] * 60);
    return 0;
}