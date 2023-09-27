#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1078b);
int sid, pid;
char fn[1000];

const int MAX_N = 2500;


void gen_one(int N, int A, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N];
    for (int i = 1; i <= N; i ++) {
        if (Ty == "eq") {
            a[i] = a[1];
            if (i == 1) a[i] = A - Rand() % max(1, A / 20);
        } else {
            a[i] = Rand() % A + 1;
        }
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(2, 1);
    gen_one(2, 2);
    gen_one(2, 10);
    gen_one(2, 100);
    gen_one(3, 100);
    gen_one(20, 100);
    gen_one(20, 100, "eq");
    gen_one(20, 1);

    sid = 2, pid = 0;
    gen_one(200, 1);
    gen_one(200, 2);
    gen_one(200, 1000);
    gen_one(200, 1000, "eq");

    sid = 3, pid = 0;
    gen_one(2500, 1, "eq");
    gen_one(2500, 2, "eq");
    gen_one(2500, 1000, "eq");
    gen_one(2500, 1e5, "eq");

    sid = 4, pid = 0;
    gen_one(2500, 2);
    gen_one(2500, 4);
    gen_one(2500, 10);
    gen_one(2500, 1e5);

    sid = 0, pid = 0;
    gen_one(200, 1000, "eq");
    gen_one(200, 1000);

    return 0;
}
