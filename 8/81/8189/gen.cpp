#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    if (0) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 1; i < 1e9; i += rand());
    }
    freopen("datax.in", "w", stdout);
    int B = 10;
    int N = 1e9;
    // N = (rand() << 15 | rand()) % N + 1;
    int T = (1 << B - 1) - 1;
    printf("%d %d\n", B, N);
    printf("%d\n", T);
    for (int s = 1; s <= T; s ++) {
        printf("0");
        for (int i = 1; i < B; i ++) {
            printf("%d", s >> i - 1 & 1);
        }
        printf("\n");
    }
    return 0;
}