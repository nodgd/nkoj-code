#include <bits/stdc++.h>

using namespace std;

int main() {
    {
        int t = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &t);
            fclose(f);
        }
        srand(t);
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", t + 1);
        fclose(f);
    }
    freopen("datax.in", "w", stdout);
    int N = 20;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1 - rand() % 3;
        j = j < 1 ? 1 : j;
        int k = rand() % 5 + 1;
        printf("%d %d %d\n", i, j, k);
    }
    return 0;
}