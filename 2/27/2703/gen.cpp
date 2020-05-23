#include <bits/stdc++.h>

using namespace std;

int main() {
    {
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
    }
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 7;
    int C = 2;
    int R = 6;
    printf("%d %d\n", 0, N);
    for (int i = 1; i <= N; i ++) {
        int fa = max(1, i - 1 - rand() % 2);
        fa = i == 1 ? 0 : fa;
        int c = (rand() << 15 | rand()) % C + 1;
        c = i == 1 ? 0 : c;
        int r = (rand() << 15 | rand()) % (R + 1);
        printf("%d %d %d\n", fa, c, r);
    }
    return 0;
}