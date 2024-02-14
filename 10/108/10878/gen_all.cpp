#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10878);
int pid;
char fn[1000];

void gen_one(int N, int M, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    fprintf(f, "%d %d\n", N, M);
    int t = 0;
    for (int i = 1; i <= M; i ++) {
        int op = Rand() % 2 + 2;
        if (Ty != "v" && Rand() % 30 == 0) op = 1;
        int x = Rand() % N;
        int y = Rand() % N;
        if (op == 1) {
            int v = Rand() % N;
            fprintf(f, "K %d\n", v);
        } else if (op == 2) {
            do {
                x = Rand() % N;
                y = Rand() % N;
            } while (x == y);
            fprintf(f, "R %d %d\n", x, y);
        } else {
            int k = Rand() % (t + 1);
            fprintf(f, "T %d %d %d\n", x, y, k);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1000, 3000);
    gen_one(300000, 300000, "v");
    gen_one(300000, 300000);
    return 0;
}