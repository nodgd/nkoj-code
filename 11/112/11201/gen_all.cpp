#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11201);
const int MAX_N = 500000 + 5;

int main() {
    for (int pid = 1; pid <= 43; pid ++) {
        static char fn[1000];
        sprintf(fn, "data/TestData%03d.in", pid);
        FILE *f = fopen(fn, "r");

        static char s0[MAX_N], s[MAX_N];
        memset(s0, 0, sizeof(s0));
        fscanf(f, "%s", s0 + 1);
        fclose(f);
        int N0 = strlen(s0 + 1);
        int N = N0 < 1e5 ? N0 : 5e5;
        
        static char fc[26], ft[6] = "ACGT";
        for (int i = 0; i < 26; i ++) fc[i] = -1;
        for (int i = 1; i <= N0; i ++) fc[s0[i] - 'a'] = 0;
        for (int i = 0, j = 0; i < 26; i ++) if (!fc[i]) fc[i] = ft[j & 3], j ++;
        for (int i = 1, j = 1; i <= N; i ++) s[i] = fc[s0[j] - 'a'], j = j < N0 ? j + 1 : 1;
        s[N + 1] = 0;

        int Q = N;
        sprintf(fn, "data/%03d.in", pid);
        f = fopen(fn, "w");
        fprintf(f, "%d %d\n", N, Q);
        fprintf(f, "%s\n", s + 1);
        for (int i = 1; i <= N; i ++) {
            unsigned long long x = Rand();
            fprintf(f, "%llu%c", x, i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            unsigned long long x = Rand();
            fprintf(f, "%llu%c", x, i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= Q; i ++) {
            int u = Rand() % N + 1;
            unsigned long long v = Rand();
            fprintf(f, "%d %llu\n", u, v);
        }
        fclose(f);
        sprintf(fn, "std.exe < data/%03d.in > data/%03d.out", pid, pid);
        system(fn);
    }
    return 0;
}