#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N], pa[MAX_N];

int main() {
    {
        int t = 0;
        FILE* f = fopen("gen2.in", "r");
        if (f) {
            fscanf(f, "%d", &t);
            fclose(f);
        }
        f = fopen("gen2.in", "w");
        fprintf(f, "%d\n", t + 1);
        fclose(f);
        srand(t);
        for (int i = 0; i < 1e9; i += rand());
    }
    int N = 10;
    int A = 1000000000 + 1;
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 ^ rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    int R = a[1];

    FILE* f = fopen("datax.in", "w");
    fprintf(f, "%d %d\n", N, R);
    for (int i = 1; i <= N; i ++) {
        int t = (rand() << 15 ^ rand()) % A;
        fprintf(f, "%d%c", t, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = (rand() << 15 ^ rand()) % (i - 1) + 1;
        fprintf(f, "%d %d\n", a[i], a[j]);
    }
    fclose(f);
    return 0;
}