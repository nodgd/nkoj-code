#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 1;
    int M = 1;
    int Q = 50;
    printf("%d\n", N);
    printf("1\n1011\n1\n");
    printf("%d\n", M);
    printf("L 1 1 R 1 1\n");
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int f1, f2;
        do {
            f1 = rand() % 6;
        } while (f1 == 2);
        do {
            f2 = rand() % 6;
        } while (f2 == 2);
        printf("%c 1 1 %c 1 1\n", "ULFRBD"[f1], "ULFRBD"[f2]);
    }
    return 0;
}