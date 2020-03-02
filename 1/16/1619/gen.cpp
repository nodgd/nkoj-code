#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data/data4.in", "w", stdout);
    int N = 50;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        long long x = 0;
        for (int j = 1; j <= 6; j ++) {
            x = x * 1000 + rand() % 1000;
        }
        double y = x / 1e16;
        printf("%.8lf\n", y);
    }
    while (true) {
        long long x = 0;
        for (int j = 1; j <= 6; j ++) {
            x = x * 1000 + rand() % 1000;
        }
        double y = x / 1e16;
        if (y < 80) {
            continue;
        }
        printf("%.8lf\n", y);
        break;
    }
    return 0;
}