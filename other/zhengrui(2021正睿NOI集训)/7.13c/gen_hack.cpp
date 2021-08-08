#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int x[MAX_N], y[MAX_N];

int main() {
    int B = 79;
    double PI = acos(-1);
    double a = PI / (B << 1) * 1;
    int N = 2;
    int X = 1e9;
    a = 0;
    

    for (int i = 1; i <= N; i ++) {
        x[i] = X / (N - 1) * (i - 1);
        x[i] = min(X, max(1, x[i]));
        y[i] = (x[i] - 1.0) * tan(a) + 1.5;
    }

    FILE *fi = fopen("hack.in", "w");
    fprintf(fi, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(fi, "%d %d\n", x[i], y[i]);
    }
    fclose(fi);

    FILE *fo = fopen("hack.out", "w");
    for (int i = 1; i <= N; i ++) {
        double d = 0;
        for (int j = 1; j <= N; j ++) {
            double dx = x[i] - x[j], dy = y[i] - y[j];
            d += sqrt(dx * dx + dy * dy);
        }
        fprintf(fo, "%.4lf\n", d);
    }
    fclose(fo);
    return 0;
}