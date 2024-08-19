#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11379);
int sid, pid;
char fn[1000];

const int MAX_N = 50000 + 5;

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int K = Rand() % min(N, 1500) + 1;
    fprintf(f, "%d %d\n", N, K);

    static int b[MAX_N];
    int B = 5e5;
    if (Ty == "B") B = 2;
    for (int i = 1; i <= N; i ++) {
        b[i] = Rand() % B + 1;
    }
    if (Ty == "A") sort(b + 1, b + 1 + N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}


int main() {
    sid = 1, pid = 0;
    gen_one(5000, "A");
    
    sid = 2, pid = 0;
    gen_one(5000, "B");

    sid = 3, pid = 0;
    gen_one(100);
    gen_one(100);

    sid = 4, pid = 0;
    gen_one(500);
    gen_one(500);

    sid = 5, pid = 0;
    gen_one(5000);
    gen_one(5000);

    sid = 6, pid = 0;
    gen_one(50000);
    gen_one(50000);

    return 0;
}