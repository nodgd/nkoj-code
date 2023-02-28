#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x102c);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

int T, N;
int fa[MAX_N];

void gen_one(int N_, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    T = 10, N = N_;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        if (N_ == 20) N = tid <= 4 ? tid : N_;
        else N = N_;

        int d = tid <= 4 ? tid : 
                tid == 5 ? sqrt(N) : 
                tid == 6 ? (N - 1) / 3 : 
                tid == 7 ? (N - 1) / 2 :
                tid == 8 ? N - 1 :
                1;
        if (tid <= 8) {
            N = (N - 1) / d;
            N = N * d + 1;
        }
        fprintf(f, "%d\n", N);

        for (int i = 2; i <= N; i ++) {
            if (Ty == 3) {
                fa[i] = 1;
            } else if (Ty == 4) {
                fa[i] = Rand() % (i - 1) + 1;
            } else {
                if (tid <= 8) {
                    fa[i] = max(i - d, 1);
                } else if (tid == 9) {
                    if (i <= N * 0.25) fa[i] = max(i - 3, 1);
                    else if (i <= N * 0.75) fa[i] = Rand() % 2 ? Rand() % (N / 4) + 1 : i - 1 - Rand() % 4;
                    else fa[i] = Rand() % 3 ? Rand() % (i - 1) + 1 : 1;
                } else {
                    if (i <= N * 0.5) fa[i] = max(i - 3, 1);
                    else if (i <= N * 0.8) fa[i] = i % 3 ? i - 1 : 1;
                    else fa[i] = Rand() % (i - 1) + 1;
                }
            }
            assert(1 <= fa[i] && fa[i] <= i - 1);
        }
        for (int i = 2; i <= N; i ++) {
            fprintf(f, "%d %d\n", i, fa[i]);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(20);
    gen_one(100);
    gen_one(2e5, 3);
    gen_one(2e5, 4);
    gen_one(3e4);
    gen_one(2e5);

    pid = 100;
    gen_one(100);
    gen_one(30000);
}