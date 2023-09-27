#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x106b);
int sid, pid;
char fn[1000];

const int MAX_N = 100 + 5;

int N, M, K;
struct Good {
    int a, b, p, q;
} g[MAX_N];

void gen_one(int N_, int M_, string Ty) {
    N = N_, M = M_;
    int P = 1e7;
    for (int i = 1; i <= N; i ++) {
        do {
            g[i].a = Rand() % M + 1;
            g[i].b = Rand() % M + 1;
        } while (g[i].a == g[i].b);
        g[i].p = Rand() % P + 1;
        g[i].q = Rand() % P + 1;
        if (sid == 3) g[i].q = g[i].p;
    }


    auto write_and_run = [] (int k) {
        FILE *f = fopen("datax.in", "w");
        fprintf(f, "%d %d %d\n", N, M, k);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d %d %d %d\n", g[i].a, g[i].p, g[i].b, g[i].q);
        }
        fclose(f);
        sprintf(fn, "std.exe < datax.in > std.out", sid, pid);
        system(fn);
    };
    for (K = 1; K <= M; K ++) {
        write_and_run(K);
        FILE *f = fopen("std.out", "r");
        int ans = -1;
        fscanf(f, "%d", &ans);
        fclose(f);
        if (ans != -1) break;
    }

    if (Ty[0] == '1' && K > 1) {
        write_and_run(K - 1);
        sprintf(fn, "mv datax.in data/%d-%02d.in", sid, ++ pid);
        system(fn);
        sprintf(fn, "mv std.out data/%d-%02d.out", sid, pid);
        system(fn);
    }
    if (Ty[1] == '1') {
        write_and_run(K);
        sprintf(fn, "mv datax.in data/%d-%02d.in", sid, ++ pid);
        system(fn);
        sprintf(fn, "mv std.out data/%d-%02d.out", sid, pid);
        system(fn);
    }
    if (Ty[2] == '1' && K + 1 <= M) {
        write_and_run(K + 1);
        sprintf(fn, "mv datax.in data/%d-%02d.in", sid, ++ pid);
        system(fn);
        sprintf(fn, "mv std.out data/%d-%02d.out", sid, pid);
        system(fn);
    }
    if (Ty[3] == '1' && K + 2 <= M) {
        write_and_run(K + 2);
        sprintf(fn, "mv datax.in data/%d-%02d.in", sid, ++ pid);
        system(fn);
        sprintf(fn, "mv std.out data/%d-%02d.out", sid, pid);
        system(fn);
    }
}

int main() {
    sid = 1, pid = 0;
    gen_one(5, 7, "1111");
    gen_one(20, 12, "1111");
    gen_one(20, 23, "0110");
    gen_one(20, 31, "0110");
    gen_one(20, 40, "1111");

    sid = 2, pid = 0;
    gen_one(5, 7, "1111");
    gen_one(20, 17, "1111");
    gen_one(20, 20, "1110");
    gen_one(37, 20, "0110");
    gen_one(100, 20, "1111");

    sid = 3, pid = 0;
    gen_one(100, 40, "1111");
    gen_one(100, 39, "1111");
    gen_one(100, 39, "1101");
    gen_one(100, 40, "1101");
    gen_one(100, 40, "1100");
    gen_one(100, 40, "1100");

    sid = 4, pid = 0;
    gen_one(100, 40, "1011");
    gen_one(100, 39, "0111");
    gen_one(100, 39, "1110");
    gen_one(100, 40, "1101");
    gen_one(100, 40, "1011");
    gen_one(100, 40, "1101");
    return 0;
}