#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data5.in", "w", stdout);
    int n = 2000;
    printf("%d\n", n);
    for (int i = 1, a; i <= n; i ++) {
        while (true) {
            a = rand() % 2019 + 1;
            // if (rand() % 2 || 1) {
            //     a = a - a % 60 + 2019 % 60;
            // }
            if (1 <= a && a <= 2019) {
                break;
            }
        }
        printf("%d%c", a, i < n ? ' ' : '\n');
    }
    return 0;
}