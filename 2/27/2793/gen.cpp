#include <bits/stdc++.h>

using namespace std;

int fath[100000 + 5];

int main() {
    {
        int sv = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &sv);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d", sv + 1);
        fclose(f);
        srand(sv);
        for (int i = 0; i < 1e9; i += rand());
    }
    FILE* f = fopen("datax.in", "w");
    
    int N = 10;
    int M = 20;
    int B = 0;
    fprintf(f, "%d %d %d\n", N, M, B);
    for (int i = 2; i <= N; i ++) {
        //fath[i] = rand() % (i - 1) + 1;
        fath[i] = i - 1;
    }
    int c0 = 0;
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 3;
        op += (op == 0 && c0 == N - 1) * 2;
        int t = rand() % i;
        int u = rand() % N;
        int k = rand() % N;
        if (op == 0) {
            c0 ++;
            while (!fath[u + 1]) {
                u = rand() % N;
            }
            fprintf(f, "%d %d %d\n", op, u, fath[u + 1] - 1);
            fath[u + 1] = 0;
        } else if (op == 1) {
            fprintf(f, "%d %d %d %d\n", op, t, u, k);
        } else {
            fprintf(f, "%d %d %d\n", op, u, k);
        }
    }
    fclose(f);
    return 0;
}