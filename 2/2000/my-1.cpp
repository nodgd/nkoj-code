#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

double A, B, C, D;

double f(double x) {
    return ((A * x + B) * x + C) * x + D;
}

double df(double x) {
    return (3 * A * x + 2 * B) * x + C;
}

double newton_iteration(double x1) {
    double x0;
    do {
        x0 = x1;
        x1 = x0 - f(x0) / df(x0);
    } while (abs(x0 - x1) > 1e-6);
    return x1;
}

int main() {
    scanf("%lf%lf%lf%lf", &A, &B, &C, &D);
    vector<double> ans;
    for (int i = -10000; i <= 10000; i ++) {
        ans.push_back(newton_iteration(i));
    }
    sort(ans.begin(), ans.end());
    for (int i = 0; i < ans.size(); i ++) {
        if (i == 0 || ans[i] > ans[i - 1] + 0.5) {
            printf("%.4lf ", ans[i]);
        }
    }
    printf("\n");
    return 0;
}