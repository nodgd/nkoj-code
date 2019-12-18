#include <bits/stdc++.h>

using namespace std;

int main() {
    {
        int x = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
    }
    int N = 100000;
    int A = 10000;
    int M = 100000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = rand() % A + 1;
        printf("%d ", a);
    }
    printf("\n");
    for (int i = 1; i <= N; i ++) {
        int l = rand() % N + 1;
        int r = rand() % N + 1;
        if (l > r) {
            swap(l, r);
        }
        printf("%d %d\n", l, r);
    }
    return 0;
}