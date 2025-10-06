#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12535);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    int M = N;
    int V = 1e6;
    if (Ty == "10") V = 10;

    static int a[MAX_N];
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % V + 1;
    }
    sort(a + 1, a + N / 4 + 1, greater<int>());
    sort(a + N / 4 + 1, a + N / 4 * 2 + 1);
    for (int i = N / 4 * 3 + 1, ir; i <= N; i = ir + 1) {
        ir = i + Rand() % 50 + 50, ir = min(ir, N);
        if (Rand() % 2) {
            sort(a + i, a + ir + 1);
        } else {
            sort(a + i, a + ir + 1, greater<int>());
        }
    }

    fprintf(fin, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%d%c", a[i], i < N ? ' ' : '\n'); 
    }
    for (int i = 1; i <= M; i ++) {
        int x = Rand() % N + 1, w = a[i];
        if (Rand() % 3) {
            for (; Rand() % 100; w += Rand() % 2 ? 1 : -1);
            w = max(min(w, V), 1);
        } else {
            w = Rand() % V + 1;
        }
        fprintf(fin, "%d %d\n", x, w);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(5e3);
    gen_one(1e5, "10");
    gen_one(1e5, "rand");
    gen_one(1e5);
    gen_one(1.5e5);
    gen_one(2e5);
}