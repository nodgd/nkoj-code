#include <bits/stdc++.h>

using namespace std;

int a[100000 + 5];

int main() {
    {
        int x = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        srand(x);
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
    }
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 5;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int b = rand() % 10 + 1;
        printf("%d %d\n", a[i], b);
    }
    return 0;
}
