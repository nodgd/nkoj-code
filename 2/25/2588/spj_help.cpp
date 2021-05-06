#include <bits/stdc++.h>

using namespace std;

int N, M;
char fn[100];
char buf[1 << 20];

int main() {
    for (int T = 1; T <= 98; T ++) {
        sprintf(fn, "data/d2p1.%02d.in", T);
        FILE *fi = fopen(fn, "r");
        fscanf(fi, "%d", &N);
        fclose(fi);

        int l = 1e9, r = -1e9;
        sprintf(fn, "data/d2p1.%02d.out", T);
        FILE *fo = fopen(fn, "r");
        for (int i = 1; i <= N; i ++) {
            fscanf(fo, "%d\n", &M);
            if (M != N) {
                printf("T=%d, i=%d, N=%d, M=%d\n", T, i, N, M);
            }
            l = min(l, M), r = max(r, M);
            fscanf(fo, "%[^\n]\n", buf);
        }
        fclose(fo);
        printf("T=%d, l=%d, r=%d\n", T, l, r);
    }
    return 0;
}