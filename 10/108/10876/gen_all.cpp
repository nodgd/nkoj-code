#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10876);
int sid, pid;
char fn[10000];

void gen_one(int N, int K, string Ty = "") {
    sprintf(fn, "data/%d-%02d", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    if (N >= 1e6) {
        N /= 5;
        K = min(K, N / 10);
    }
    fprintf(f, "%d %d\n", N, K);
    int A = 1e9;
    if (Ty == "1064") A = 1064;
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }

    fclose(f);
    sprintf(fn, "std.exe data/%d-%02d data/%d-%02d.in data/%d-%02d.out", sid, pid, sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(5000, 1);
    gen_one(5000, 10);
    gen_one(5000, 100);
    gen_one(5000, 1000);
    
    sid = 2, pid = 0;
    gen_one(1e6, 10, "1064");
    gen_one(1e6, 1000, "1064");
    gen_one(1e6, 100000, "1064");

    sid = 3, pid = 0;
    gen_one(1e6, 1);

    sid = 4, pid = 0;
    gen_one(1e6, 10);
    gen_one(1e6, 1000);
    gen_one(1e6, 100000);

    sid = 5, pid = 0;
    gen_one(5e6, 50);
    gen_one(5e6, 5000);
    gen_one(5e6, 500000);
    return 0;
}