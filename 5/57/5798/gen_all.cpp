#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(5798);
int pid;
char fn[100];

const int MAX_N = 200000 + 5;

void gen_one(int N, int M, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d %d\n", N, M);
    bitset<MAX_N> vis;
    for (int i = 1, b; i <= N; i ++) {
        if (Ty == "bi=i") {
            b = i;
        } else  {
            do {
                b = Rand() % M + 1;
            } while (vis[b]);
        }
        vis[b] = 1;
        fprintf(f, "%d%c", b, i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 10);
    gen_one(10, 1000);
    gen_one(100, 1e4);
    gen_one(1e5, 2e5, "bi=i");
    gen_one(1e5, 2e5);
    return 0;
}