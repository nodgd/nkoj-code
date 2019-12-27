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
        fprintf(f, "%d\n", t + 1);
        fclose(f);
        srand(t);
    }
    // srand(time(0));
    freopen("data/data1.in", "w", stdout);
    int N = 1000;
    int M = 1000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 2 ? 1 : 2;
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        printf("%d %d %d\n", op, l, r);
    }
    return 0;
}