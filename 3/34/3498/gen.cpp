#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N][4];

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
    freopen("data/data10.in", "w", stdout);
    int N = 100000;
    printf("%d\n", N);
    for (int k = 0; k < 4; k ++) {
        for (int i = 1; i <= N; i ++) {
            int j = (rand() << 15 | rand()) % i + 1;
            if (k == 0) j = i;
            if (k == 1) j = max(1, i - 1 - rand() % 10);
            if (k == 2) j = max(1, i - 1 - rand() % 100);
            if (k == 3) j = max(1, i - 1 - rand() % 1000);
            a[i][k] = a[j][k];
            a[j][k] = i;
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d %d %d %d\n", a[i][0], a[i][1], a[i][2], a[i][3]);
    }
    return 0;
}