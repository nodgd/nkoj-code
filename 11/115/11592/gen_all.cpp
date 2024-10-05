#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1157d + 2);
int sid, pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    int P = 998244353;
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % P;
        if (pid == 1) a = Rand() % 10;
        if (sid == 3) a = P + 1 >> 1;
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(3);
    gen_one(3);

    sid = 2, pid = 0;
    gen_one(7);
    gen_one(7);
    gen_one(6);

    sid = 3, pid = 0;
    gen_one(16);
    gen_one(20);
    gen_one(23);
    gen_one(24);

    sid = 4, pid = 0;
    gen_one(12);
    gen_one(12);

    sid = 5, pid = 0;
    gen_one(18);
    gen_one(18);

    sid = 6, pid = 1;
    gen_one(20);

    sid = 7, pid = 1;
    gen_one(23);

    sid = 8, pid = 1;
    gen_one(24);

    sid = 9, pid = 1;
    gen_one(50);

    sid = 10, pid = 1;
    gen_one(200);
    
    sid = 11, pid = 1;
    gen_one(500);

    sid = 12, pid = 1;
    gen_one(1000);
    return 0;
}