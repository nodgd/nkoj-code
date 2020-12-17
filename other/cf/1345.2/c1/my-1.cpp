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
            double res = 0.5 / tan(c * 0.5);
            ans[N] = res * 2;
        }
        printf("%.10lf\n", ans[N]);
    }
    return 0;
}