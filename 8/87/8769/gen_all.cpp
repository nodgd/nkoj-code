#include <bits/stdc++.h>

using namespace std;

typedef double f64;
typedef unsigned long long u64;

struct Query {
    int n;
    u64 k;
    f64 p;
} q[10000 + 5];

void gen(int cid, int N, int T, string Ty = "") {
    mt19937_64 Rand;
    Rand.seed(cid * 12321);
    printf("cid=%2d    N=%2d    T=%5d\n", cid, N, T);

    if (Ty == "k") {
        for (int i = 1; i <= T; i ++) {
            if (T >= N * 2 && i <= N * 2) {
                q[i].n = i + 1 >> 1;
                q[i].k = i & 1 ? 1 : 1ull << q[i].n;
            } else {
                q[i].n = Rand() % N + 1;
                q[i].k = Rand() & 1 ? 1 : 1ull << q[i].n;
            }
        }
    } else {
        for (int i = 1; i <= T; i ++) {
            for (q[i].n = N; q[i].n > 1 && Rand() % 4 == 0; q[i].n --);
            q[i].k = Rand() & (1ull << q[i].n) - 1;
            q[i].k ++;
            q[i].p = (f64)(Rand() & 0xffffffff) / 0xffffffff;
            if (i > 1 && Ty == "p") {
                q[i].p = q[i - 1].p;
            }
        }
    }
    shuffle(q + 1, q + 1 + T, Rand);

    static char buf[100], fn[100];
    sprintf(fn, "%d", cid);
    if (cid < 0) {
        sprintf(fn, "champion%d", -cid);
    }
    sprintf(buf, "data/%s.in", fn);
    FILE *f = fopen(buf, "w");
    fprintf(f, "%d\n", T);
    for (int i = 1; i <= T; i ++) {
        fprintf(f, "%d %llu %.6lf\n", q[i].n, q[i].k, q[i].p);
    }
    fclose(f);

    sprintf(buf, "my-1.exe < data/%s.in > data/%s.ans", fn, fn);
    system(buf);
}

int main() {
    int cid = 0;

    // 1-5
    gen(++ cid, 4, 10);
    gen(++ cid, 8, 10);
    gen(++ cid, 12, 10);
    gen(++ cid, 20, 10000, "p");
    gen(++ cid, 20, 10000);

    // 6-10
    gen(++ cid, 40, 100, "k");
    gen(++ cid, 40, 100, "p");
    gen(++ cid, 63, 100, "k");
    gen(++ cid, 63, 10000);
    gen(++ cid, 63, 10000);

    //sample 2-3
    gen(-2, 20, 20, "k");
    gen(-3, 20, 100);
    return 0;
}