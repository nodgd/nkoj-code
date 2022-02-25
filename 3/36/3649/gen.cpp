#include <bits/stdc++.h>

using namespace std;

int main() {
    for (int p = 0; p <= 0; p ++) {
        printf("p=%d\n", p);
        static char fn[100];
        sprintf(fn, "data/TestData%03d.in", p);
        FILE *fi = fopen(fn, "r");
        sprintf(fn, "data/TestData%03d.out", p);
        FILE *fo = fopen(fn, "r");
        sprintf(fn, "data/%d.in", p);
        FILE *fp = fopen(fn, "w");
        sprintf(fn, "data/%d.out", p);
        FILE *fq = fopen(fn, "w");

        int N, x, ans = 0;
        fscanf(fi, "%d", &N);
        fprintf(fp, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fscanf(fi, "%d", &x);
            fprintf(fp, "%d %d\n", x > 0 ? 1 : 2, abs(x) ^ ans);
            fscanf(fo, "%d", &ans);
            fprintf(fq, "%d\n", ans);
        }
        fclose(fi), fclose(fo);
        fclose(fp), fclose(fq);
    }
    return 0;
}