#include <bits/stdc++.h>

using namespace std;

int main() {
    // {
    //     int x = 0;
    //     FILE *f = fopen("gen.in", "r");
    //     if (f) {
    //         fscanf(f, "%d", &x);
    //         fclose(f);
    //     }
    //     f = fopen("gen.in", "w");
    //     fprintf(f, "%d\n", x + 1);
    //     fclose(f);
    //     srand(x);
    // }
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 500000;
    int Z = 22;
    printf("%d\n", N);
    static int d[500000 + 5];
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = N * 0.25;
        if (i > N * 0.50) j = i - 1;
        if (i > N * 0.75) 
            j = (rand() << 15 | rand()) % (i - 1) + 1;
        d[i] = d[j] + 1;
        // assert(d[i] <= 30);
        char t = 'a' + rand() % Z;
        printf("%d %c\n", j, t);
    }
    return 0;
}