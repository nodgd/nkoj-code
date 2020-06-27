#include <bits/stdc++.h>

using namespace std;



int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data3.in", "w", stdout);
    int N = 16;
    int X = 16;
    printf("%d\n", N);
        int x = rand() % X;
    for (int i = 1; i < N; i ++) {
        int j = (rand() << 15 | rand()) % i;
        j = i - 1;
        printf("%d %d %d\n", i, j, x);
    }
    return 0;
}