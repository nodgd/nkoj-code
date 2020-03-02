#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 200;
    int M = 1000;
    int C = 1000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int a, b, c, d;
        while (true) {
            a = rand() % (N - 1) + 1;
            b = rand() % (N - 1) + 2;
            if (rand() % 6 == 0) a = 1;
            else if (rand() % 5 == 0) b = N;
            if (a == b) {
                continue;
            }
            c = rand() % C + 1;
            c = 1000 - rand() % 10;
            d = rand() % (int)(C * 1.3 + 1) - C * 0.3;
            d = -1000 + rand() % 10;
            break;
        }
        printf("%d %d %d %d\n", a, b, c, d);
    }
    return 0;
}