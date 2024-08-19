#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11130);
int pid;
char fn[1000];

void gen_one(int N, int M, int Q, int A) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    if (pid == 2) N -= Rand() % 10 + 1;
    if (pid == 3) M -= Rand() % 10 + 1;
    Q = min(Q, A * 2);
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int b = Rand() % A + 1;
        fprintf(f, "%d%c", b, i < M ? ' ' : '\n');
    }
    set<int> qs;
    for (int i = 1; i <= Q; i ++) {
        int x;
        do{
            x = Rand() % (A * 2) + 1;
        } while (qs.count(x));
        qs.insert(x);
        fprintf(f, "%d\n", x);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e5, 1e5, 1e5, 5);
    gen_one(1e5, 1e5, 1e5, 1e5);
    gen_one(1e5, 1e5, 1e5, 1e5);
    gen_one(1e5, 1e5, 1e5, 1e5);
}