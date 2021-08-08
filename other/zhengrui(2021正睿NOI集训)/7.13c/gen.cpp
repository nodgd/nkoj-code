#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax2.in", "w", stdout);
    int N = 200000;
    int A = 1000000000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % A + 1;
        int y = (rand() << 15 | rand()) % A + 1;
        printf("%d %d\n", x, y);
    }
    return 0;
}