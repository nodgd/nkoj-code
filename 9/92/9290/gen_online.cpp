#include <bits/stdc++.h>

using namespace std;

char fn[100];

int main() {
    for (int pid = 0; pid <= 10; pid ++) {
        sprintf(fn, "philosopher%d.in", pid);
        FILE *fi = fopen(fn, "r");
        sprintf(fn, "philosopher%d.out", pid);
        FILE *fo = fopen(fn, "r");
        sprintf(fn, "%d.in", pid);
        FILE *fin = fopen(fn, "w");
        sprintf(fn, "%d.out", pid);
        FILE *fout = fopen(fn, "w");

        int N, x, y;
        long long ans = 0;
        fscanf(fi, "%d", &N);
        fprintf(fin, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fscanf(fi, "%d%d", &x, &y);
            x += ans & 0xfffff;
            y += ans & 0xfffff;
            fprintf(fin, "%d %d\n", x, y);
            fscanf(fo, "%lld", &ans);
            fprintf(fout, "%lld\n", ans);
        }
        fclose(fi), fclose(fo);
        fclose(fin), fclose(fout);
    }
    return 0;
}