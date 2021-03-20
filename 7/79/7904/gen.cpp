#include <bits/stdc++.h>

using namespace std;

int main() {
    freopen("datax.in", "w", stdout);
    int N = 2000;
    int M = 3000;
    printf("%d %d\n", N, M);
    for (int i = M; i >= 1; i --) {
        if (i > N) {
            printf("%d %d %d\n", 1, 1, N);
        } else if (i > N / 2) {
            int x = i - N / 2;
            printf("%d %d %d\n", N / 2 + 1, x, N / 2);
        } else {
            int x = i;
            printf("%d %d %d\n", 1, x, N / 2);
        }
    }
    return 0;
}