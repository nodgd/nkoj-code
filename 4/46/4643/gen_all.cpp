#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(4643);
int pid;
char fn[10000];

void gen_one(int N, int P, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int Q = N;
    int A = 1e5;
    if (pid <= 8) {
        (pid & 1 ? N : Q) -= Rand() % max(1, N / 50) + 1;
    }
    static set<int> sp;
    int p = P;
    do {
        if (pid == 1 || pid == 3 || pid == 8 || pid == 102) {
            p = P - (Rand() % (P / 10) | 1);
        } else {
            p = P - (Rand() % (P / 10) & ~1);
        }
    } while (sp.count(p));
    P = p;
    sp.insert(P);

    fprintf(f, "%d %d %d\n", N, Q, P);
    fprintf(stderr, "pid=%d, N=%d,Q=%d,P=%d\n", pid, N, Q, P);
    
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int k = Rand() % 2;
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (Ty.front() == 'm' && k == 0) l = 1, r = N;
        if (Ty.back() == 'q' && k == 1) l = 1, r = N;
        if (l > r) swap(l, r);
        int x = Rand() % A + 1;
        if (k == 0) {
            fprintf(f, "%d %d %d %d\n", k, l, r, x);
        } else {
            fprintf(f, "%d %d %d\n", k, l, r);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    pid = 101;
    gen_one(100, 100);
    gen_one(100000, 100000);

    pid = 0;
    gen_one(10, 100);
    gen_one(100, 100);
    gen_one(100000, 100);

    gen_one(100000, 100000, "m+q");
    gen_one(100000, 100000, "m");
    gen_one(100000, 100000, "q");

    gen_one(50000, 50000);
    gen_one(70000, 70000);
    gen_one(85000, 85000);
    gen_one(100000, 100000);
    return 0;
}