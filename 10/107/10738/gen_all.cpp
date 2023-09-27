#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf186300 + 'g');
int pid;
char fn[1000];

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % N + 1;
        fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e5, "rand");
    gen_one(1e6, "rand");

}