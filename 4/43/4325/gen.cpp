#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 300000;
    int M = 300000;
    int Q = 300000;
    printf("%d %d %d\n", N, M, Q);
    for (int i = 1; i <= Q; i ++) {
        int x = rand() % N  +1;
        int y = rand() % M + 1;
        printf("%d %d\n", x, y);
    }
    return 0;
}