#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x101c);
int pid;
char fn[100];

const int MAX_N = 200 + 5;
const int P = 998244353;


void gen_one(int N, int M, string ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    static int e[MAX_N][MAX_N];
    memset(e, 0, sizeof(e));
    for (int i = 1; i <= M; i ++) {
        int a, b, c, d;
        if (i < N) {
            a = Rand() % i + 1;
            b = i + 1;
        } else {
            while (1) {
                a = Rand() % N + 1;
                b = Rand() % N + 1;
                if (a == b) continue;
                if (ty == "simple" && e[a][b]) continue;
                break;
            }
        }
        c = Rand() % P;
        d = Rand() % P;
        if (ty == "d=1") d = 1;
        fprintf(f, "%d %d %d %d\n", a, b, c, d);
        e[a][b] = e[b][a] = 1;
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(8, 20, "simple");
    gen_one(8, 20, "simple");
    gen_one(16, 100);
    gen_one(16, 100);
    gen_one(200, 1e5, "d=1");
    gen_one(200, 1e5, "d=1");
    gen_one(200, 1e5, "d=1");
    gen_one(200, 1e5);
    gen_one(200, 1e5);
    gen_one(200, 1e5);
    return 0;
}