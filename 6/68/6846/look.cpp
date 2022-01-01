#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, fath[MAX_N], dep[MAX_N], D;
long long P, B, C, a[MAX_N];

int main() {
    for (int T = 1; T <= 10; T ++) {
        static char fn[100];
        sprintf(fn, "data/%d.in", T);
        FILE *f = fopen(fn, "r");
        fscanf(f, "%d%lld%lld%lld", &N, &P, &B, &C);
        for (int i = 1; i <= N; i ++) {
            fscanf(f, "%lld", &a[i]);
        }
        sort(a + 1, a + 1 + N);
        a[0] = a[N + 1] = -1;
        int A = 0, AC = 0, c = 0;
        for (int i = 1; i <= N + 1; i ++) {
            if (a[i] != a[i - 1]) {
                AC = max(AC, c);
                c = 1;
                A ++;
            } else {
                c ++;
            }
        }
        dep[1] = 1;
        for (int i = 2; i <= N; i ++) {
            fscanf(f, "%d", &fath[i]);
            assert(fath[i] <= i - 1);
            dep[i] = dep[fath[i]] + 1;
            D = max(D, dep[i]);
        }
        int *a = dep;
        sort(a + 1, a + 1 + N);
        a[0] = a[N + 1] = -1;
        int D = 0, DC = 0, dc = 0;
        for (int i = 1; i <= N + 1; i ++) {
            if (a[i] != a[i - 1]) {
                DC = max(DC, dc);
                dc = 1;
                D ++;
            } else {
                dc ++;
            }
        }
        fclose(f);
        printf("T=%d, N=%d,P=%lld(%.1lf),B=%lld,C=%lld\n    A=%d, AC=%d,  max_dep=%d,D=%d,DC=%d\n", 
            T, N, P, log10(P), B, C, A, AC, dep[N], D, DC
        );
    }
    return 0;
}