#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int T = 100000;
    printf("%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int x = rand() % 2000 + 1;
        int y = rand() % 2000 + 1;
        int z = rand() % 2000 + 1;
        printf("%.2lf %.2lf %.2lf\n", x * 0.01, y * 0.01, z * 0.01);
    }
    return 0;
}