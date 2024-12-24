#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 200000 + 5;
char fn[1000];

int main() {
    static int N, Q;
    static int qx[MAX_N];
    static i64 a[MAX_N], qy[MAX_N];
    const i64 A = 1e12;
    
    for (int pid = 1; pid <= 38; pid ++) {
        sprintf(fn, "data_old/TestData%03d.in", pid);
        FILE *fin = fopen(fn, "r");
        sprintf(fn, "data_new/TestData%03d.in", pid);
        FILE *fout = fopen(fn, "w");

        set<i64> s;
        int ok = 1;

        ok &= fscanf(fin, "%d%d", &N, &Q) == 2;
        ok &= 1 <= N && N <= 2e5;
        ok &= 0 <= Q && Q <= 2e5;
        for (int i = 1; i <= N; i ++) {
            ok &= fscanf(fin, "%lld", &a[i]) == 1;
            ok &= 1 <= a[i] && a[i] <= A;
            if (1 <= a[i] && a[i] <= A) s.insert(a[i]);
        }
        for (int i = 1; i <= Q; i ++) {
            ok &= fscanf(fin, "%d%lld", &qx[i], &qy[i]) == 2;
            ok &= 0 <= qx[i] && qx[i] <= 1;
            ok &= 1 <= qy[i] && qy[i] <= A;
            if (1 <= qy[i] && qy[i] <= A) s.insert(qy[i]);
        }
        if (!ok) {
            printf("bad data: %s\n", fn);
            i64 m = A;
            map<i64,i64> f;
            for (int i = 1; i <= N; i ++) {
                if (a[i] < 1 || a[i] > A) {
                    if (!f.count(a[i])) {
                        for (; s.count(m); m --);
                        f[a[i]] = m;
                    }
                    a[i] = m;
                }
            }
            for (int i = 1; i <= Q; i ++) {
                if (qy[i] < 1 || qy[i] > A) {
                    if (!f.count(qy[i])) {
                        for (; s.count(m); m --);
                        f[qy[i]] = m;
                    }
                    qy[i] = m;
                }
            }

            s.clear();
            for (int i = 1; i <= N; i ++) {
                assert(!s.count(a[i]));
                s.insert(a[i]);
            }
            for (int i = 1; i <= Q; i ++) {
                qx[i] = s.count(qy[i]) ? 0 : 1;
            }
        }
        
        fprintf(fout, "%d %d\n", N, Q);
        for (int i = 1; i <= N; i ++) {
            fprintf(fout, "%lld%c", a[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= Q; i ++) {
            fprintf(fout, "%d %lld\n", qx[i], qy[i]);
        }
        fclose(fin);
        fclose(fout);
        sprintf(fn, "std.exe < data_new/TestData%03d.in > data_new/TestData%03d.out", pid, pid);
        system(fn);
    }
    return 0;
}