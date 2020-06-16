#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax1.in", "w", stdout);
    int n = 100000;
    printf("%d\n", n);
    for (int i = 1; i <= n; i ++) {
        double x = rand() * 0.01;
        printf("%.2lf\n", x);
    }
    return 0;
}