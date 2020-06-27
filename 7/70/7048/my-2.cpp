#include <bits/stdc++.h>

using namespace std;

int n, N, x[1 << 10];

int main() {
    scanf("%d", &n);
    N = pow(2, n);
    for (int i = 0; i < N; i ++) {
        x[i] = 1;
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            if (j >= N - i) {
                printf(".");
            } else if (x[j]) {
                printf("#");
            } else {
                printf("_");
            }
            if (j > 0) {
                x[j] = (x[j] + x[j - 1]) % 2;
            }
        }
        printf("\n");
    }
    return 0;
}