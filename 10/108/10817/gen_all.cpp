#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x1081b);
int sid, pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 200000 + 5;

void gen_one(int N_, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    if (!sid) sprintf(fn, "data/disaster%d.in", pid);
    FILE *f = fopen(fn, "w");

    int N = N_, Q = N_;
    if (Rand() & 1) {
        for (; N > N_ / 2 && Rand() % 3 == 0; N --);
    } else {
        for (; Q > N_ / 2 && Rand() % 3 == 0; Q --);
    }
    i64 S = 1e12;
    static i64 a[MAX_N];
    
    if (Ty == "a=1") {
        S = N / 3 + Rand() % (N / 3);
        for (int i = 1; i <= N; i ++) a[i] = 1;
    } else {
        i64 A = 1e12, SA = 0;
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % A + 1;
            SA += a[i];
        }
        S = A - Rand() % (A / 4);
        A -= Rand() % (A / 2);
        for (int i = 1; i <= N; i ++) {
            a[i] = 1.0 * a[i] / SA * A;
        }
    }

    fprintf(f, "%d %lld\n", N, S);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%lld%c", a[i], i < N ? ' ' : '\n');
    }
    fprintf(f, "%d\n", Q);
    static int ql[MAX_N], qr[MAX_N];
    if (Ty == "lr+") {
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
        }
    } else {
        for (int i = 1; i <= Q; i ++) {
            ql[i] = Rand() % N + 1;
            qr[i] = Rand() % N + 1;
            if (ql[i] > qr[i]) swap(ql[i], qr[i]);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        fprintf(f, "%d %d\n", ql[i], qr[i]);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    if (!sid) sprintf(fn, "std.exe < data/disaster%d.in > data/disaster%d.ans", pid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(300);
    gen_one(300);
    gen_one(300);
    gen_one(300);
    gen_one(300);

    sid = 2, pid = 0;
    gen_one(5000);
    gen_one(5000);
    gen_one(5000);
    gen_one(5000);
    gen_one(5000);

    sid = 3, pid = 0;
    gen_one(200000, "a=1");
    gen_one(200000, "a=1");

    sid = 4, pid = 0;
    gen_one(200000, "lr+");
    gen_one(200000, "lr+");

    sid = 5, pid = 0;
    gen_one(200000);
    gen_one(200000);

    sid = 0, pid = 1;
    gen_one(5000);
    gen_one(200000, "a=1");
    gen_one(200000, "lr+");

    return 0;
}