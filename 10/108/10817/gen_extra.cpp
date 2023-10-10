#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x1081c);
int pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 200000 + 5;

void gen_extra(int N_, string Ty = "") {
    sprintf(fn, "extra%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int N = N_;
    int Q = N_;
    i64 S = 1e12;
    static i64 a[MAX_N];

    if (1) {
        i64 A = 1e12, SA = 0;
        int lga = 40;
        for (int i = 1; i <= N; i ++) {
            if (i % (N / 40 == 0)) lga --;
            int k = 1e9;
            for (int j = 1; j <= 3; j ++) {
                k = min(k, (int)(Rand() % lga));
            }
            for (a[i] = 0; k --; a[i] = a[i] << 1 | Rand() & 1);
            a[i] = min(a[i], A);
            SA += a[i];
        }
        S = Rand() % (A / 10);
        A -= Rand() % (A / 2);
        for (int i = 1; i <= N; i ++) {
            a[i] = 1.0 * a[i] / SA * A;
        }
    }

    fprintf(f, "%d %lld\n", N, S);
    i64 sum_a = 0;
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%lld%c", a[i], i < N ? ' ' : '\n');
        assert(a[i] <= 1e12);
        sum_a += a[i];
        assert(sum_a <= 1e12);
    }
    fprintf(stderr, "sum_a=%lld\n", sum_a);
    fprintf(stderr, "S    =%lld\n", S);
    fprintf(f, "%d\n", Q);
    if (Ty == "lr+") {
        static int ql[MAX_N], qr[MAX_N];
        for (int i = 1; i <= Q; i ++) {
            ql[i] = qr[i] = 0;
        }
        for (int i = 1; i <= N; i ++) {
            int l = Rand() % N + 1;
            int r = Rand() % N + 1;
            if (i == 1) l = r = 1;
            if (l < r) swap(l, r);
            ql[l] ++, qr[r] ++;
        }
        for (int i = 1; i <= Q; i ++) {
            ql[i] += ql[i - 1];
            qr[i] += qr[i - 1];
            assert(ql[i] <= qr[i]);
            assert(ql[i - 1] <= ql[i]);
            assert(qr[i - 1] <= qr[i]);
            fprintf(f, "%d %d\n", ql[i], qr[i]);
        }
    } else {
        for (int i = 1; i <= Q; i ++) {
            int l = Rand() % N + 1;
            int r = Rand() % N + 1;
            if (l > r) swap(l, r);
            fprintf(f, "%d %d\n", l, r);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < extra%d.in > extra%d.out", pid, pid);
    system(fn);
}

int main() {
    pid = 0;
    gen_extra(200000);
    gen_extra(200000, "lr+");
    gen_extra(5000);
    gen_extra(300);

    return 0;
}