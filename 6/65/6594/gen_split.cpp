#include <bits/stdc++.h>

using namespace std;

int T, N, P;
char fn[100];

int main() {
    FILE *fi = fopen("data_all.in", "r");
    fscanf(fi, "%d", &T);
    for (; T --; ) {
        P ++;
        sprintf(fn, "data/data%d.in", P);
        FILE *fo = fopen(fn, "w");
        fscanf(fi, "%d", &N);
        fprintf(fo, "%d\n", N);
        printf("Case %d: N=%d\n", P, N);
        for (int i = 1, x; i <= N; i ++) {
            fscanf(fi, "%d", &x);
            fprintf(fo, "%d%c", x, i < N ? ' ' : '\n');
        }
        for (int i = 1, x; i <= N; i ++) {
            fscanf(fi, "%d", &x);
            fprintf(fo, "%d%c", x, i < N ? ' ' : '\n');
        }
        fclose(fo);
    }
    fclose(fi);
    return 0;
}