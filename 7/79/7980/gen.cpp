#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 100000;
    int M = N;
    printf("0 %d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        printf("%d %d\n", j, i);
    }
    printf("%d\n", M);
    for (int i = 1; i <= M; i ++) {
        printf("%d %d\n", 1, N);
    }
    return 0;
}