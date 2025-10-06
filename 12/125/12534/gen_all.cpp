#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(12534);
int pid;
char fn[1000];

typedef unsigned long long u64;
const int MAX_N = 100000 + 5;

struct LinearBasis {
    int n;
    u64 vis, b[70];
    void push(u64 x) {
        for (int i = 63; i >= 0; i --) {
            if (x >> i & 1) {
                if (!b[i]) {
                    b[i] = x;
                    n ++;
                    vis |= 1ull << i;
                    break;
                } else {
                    x ^= b[i];
                }
            }
        }
    }
    u64 run(u64 x) {
        for (int i = 63; i >= 0; i --) {
            x = min(x, x ^ b[i]);
        }
        return x;
    }
    void clear() {
        n = 0, vis = 0;
        for (int i = 63; i >= 0; i --) {
            b[i] = 0;
        }
    }
    u64 get(u64 s) {
        u64 x = 0;
        for (int i = 63; i >= 0; i --) {
            if (s >> i & 1) x ^= b[i];
        }
        return x;
    }
    void random(u64 f[]) {
        static LinearBasis tmp;
        for (tmp.clear(); tmp.n < n; ) {
            u64 x = get(Rand() - 1 & vis);
            if (tmp.run(x)) {
                f[tmp.n] = x;
                tmp.push(x);
            }
        }
    }
};

void gen_one(int N, int Q, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    u64 mask = M == 64 ? ~0ull : (1ull << M) - 1;

    static int p[70];
    static u64 f[70];
    static LinearBasis b[70], a[MAX_N];

    // 先生成线性基的前缀交
    b[0].clear();
    for (int i = 1; i <= M; i ++) {
        b[i] = b[i - 1];
        for (; b[i].n < i; b[i].push(Rand() & mask));
    }
    reverse(b, b + M + 1);

    // 然后安排关键前缀的长度，以确保线性基大小总和不超过1e6，这会使前缀交递减的比较快，没办法
    for (int i = 0, ok; i < M; i += ok) {
        p[i] = Rand() % (N - 1) + 1, ok = 1;
        for (int j = 0; j < i; j ++) ok &= p[i] != p[j];
    }
    sort(p, p + M), p[M] = N;
    int sp = 0;
    for (int i = 0; i < M; i ++) sp += p[i];
    while (sp > 1e6 - 1.5e5) {
        int i = min(Rand() % (M - 1), Rand() % (M - 1));
        if (i && p[i - 1] + 10 > p[i]) continue;
        if (!i && p[i] > 10) continue;
        p[i] --, sp --;
    }

    // 把N个线性基弄出来，再随便塞点垃圾进去
    for (int i = 0, j = 1; i <= M; i ++) {
        for (; j <= p[i]; j ++) a[j] = b[i];
    }
    for (int i = N; a[i].n < 2; i --) {
        while (a[i].n < 2 && sp < 1e6) {
            u64 x = Rand() & mask;
            if (a[i - 1].run(x) && a[i].run(x)) {
                a[i].push(x), sp ++;
            }
        }
    }
    while (sp < 1e6 && sp < N * (M - 5)) {
        for (int i = Rand() % N + 1; a[i].n < M && Rand() % 3 && sp < 1e6; ) {
            u64 x = Rand() & mask;
            if (a[i - 1].run(x) && a[i].run(x)) {
                a[i].push(x), sp ++;
            }
        }
    }
    
    // 每个线性基随机重构，作为输入
    sp = 0;
    fprintf(fin, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        a[i].random(f);
        sp += a[i].n;
        fprintf(fin, "%d", a[i].n);
        for (int j = 0; j < a[i].n; j ++) {
            fprintf(fin, " %llu", f[j]);
        }
        fprintf(fin, "\n");
    }
    assert(sp <= 1e6);

    // 生成询问，适当生成一些靠后的，毕竟前期线性基的交的大小递减比较快
    for (int i = 1; i <= Q; i ++) {
        int j = Rand() % M; // b[j]有但b[j+1]没有
        while (1) {
            u64 x = b[j].get(Rand() & b[j].vis);
            if (b[j + 1].run(x)) {
                fprintf(fin, "%llu\n", x);
                break;
            }
        }
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e3, 1e3, 64);
    gen_one(1e5, 1e6, 20);
    gen_one(1e5, 1e6, 64);
    return 0;
}