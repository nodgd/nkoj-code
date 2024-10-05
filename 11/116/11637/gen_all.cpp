#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11637);
int pid;
char fn[1000];

void gen_one(int N, int K, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    static int a[105][6];
    fprintf(f, "%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        if (i > 10 && Rand() % 3 == 0) {
            int ii = Rand() % (i - 1) + 1;
            for (int j = 0; j < 6; j ++) {
                a[i][j] = a[ii][j];
                if (Rand() % 100) continue;
                a[i][j] = Rand() % 10;
            }
        } else {
            for (int j = 0; j < 6; j ++) {
                a[i][j] = Rand() % 10;
            }
        }
        if (Ty == "hack") {
            for (int j = 0; j < 6; j ++) {
                a[i][j] = ((i - 1) * 6 + j) % 10;
            }
        }
        for (int j = 0; j < 6; j ++) {
            fprintf(f, "%d%c", a[i][j], j < 5 ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 1e5);
    gen_one(2, 1e5);
    gen_one(5, 1e5);
    gen_one(10, 1e5);
    gen_one(15, 1e5);
    gen_one(35, 1e5);
    gen_one(50, 1e5);
    gen_one(60, 1e5);
    gen_one(75, 1e5);
    gen_one(100, 1e5);

    gen_one(100, 1e5, "hack");
}