#include <bits/stdc++.h>

using namespace std;

const double PI = 3.1415926535897932384626433832795;

int T, N;
double ans[205];

int main() {
    scanf("%d", &T);
    while (T --) {
        scanf("%d", &N);
        if (!ans[N]) {
            double c = PI / N;
            double r = 0.5 / sin(c * 0.5);
            double res = 0;
            for (int i = 1; i * c < PI * 0.5; i ++) {
                double tmp = r * sin(i * c) + r * cos(i * c);
                res = max(res, tmp);
            }
            ans[N] = res * sqrt(2);
        }
        printf("%.10lf\n", ans[N]);
    }
    return 0;
}