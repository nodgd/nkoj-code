#include <bits/stdc++.h>

using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    if (N == 1) {
        printf("0\n");
    } else if (N == 2) {
        printf("-1\n");
    } else {
        printf("%d\n", N + 2 >> 2);
        if (N % 4 == 0) {
            for (int x = 1, y = N >> 1; x < y; x ++, y --) {
                printf("%d %d\n", x, y);
            }
        } else if (N % 4 == 1) {
            printf("%d %d\n", N + 4 >> 2, N);
            for (int x = 2, y = N >> 1; x < y; x ++, y --) {
                printf("%d %d\n", x, y);
            }
        } else {
            for (int x = 1, y = N + 2 >> 1; x < y; x ++, y --) {
                printf("%d %d\n", x, y);
            }
        }
    }
    return 0;
}