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
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", t);
        srand(t + 1);
    }
    int N = 24;
    int C = 10000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i - rand() % 5 - 1;
        j = j < 1 ? 1 : j;
        int t = rand() % C + 1;
        printf("%d %d %d\n", i, j, t);
    }
    return 0;
}