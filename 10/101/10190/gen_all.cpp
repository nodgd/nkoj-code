#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1019cc);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, Q;
int a[MAX_N];

void gen_one(int N_, int Q_, int Ty, string Yy = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, Q = Q_;
    fprintf(stderr, "%s  N=%d,Q=%d,Ty=%d,Yy=%s\n", fn, N, Q, Ty, Yy.c_str());
    int A = 1e9;
    fprintf(f, "%d %d\n", N, Q);
    int X, Y;
    do {
        X = Rand() % 100000 + 100000;
        Y = Rand() % 100000 + 100000;
    } while (__gcd(X, Y) < min(X, Y) * 0.2 || X == Y);
    for (int i = 1; i <= N; i ++) {
        if (Ty % 10 == 1) {
            a[i] = Rand() % A + 1;
        } else if (Ty % 10 == 2) {
            int x, y; 
            for (x = 1; x << 1 <= A && Rand() % 2 == 0; x <<= 1);
            do {
                y = Rand() % (A / x) + 1;
            } while (~y & 1);
            a[i] = x * y;
        } else {
            if (Rand() % 1000 == 0) {
                a[i] = Rand() % A + 1;
            } else {
                a[i] = Rand() % 2 ? X : Y;
                a[i] *= Rand() % max(1, A / a[i]) + 1;
            }
        }
        assert(1 <= a[i] && a[i] <= A);
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int l, r, x, y;
        if (Ty / 10 == 1) {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
        } else if (Ty / 10 == 2) {
            if (i <= Q * 0.9) {
                do {
                    l = Rand() % N + 1;
                    r = l + Rand() % 4;
                } while (r > N);
            } else {
                do {
                    l = Rand() % N + 1;
                    r = Rand() % N + 1;
                    if (l > r) swap(l, r);
                } while (r - l < N * 0.5);
            }
        } else {
            if (i <= Q * 0.9) {
                l = 1 + Rand() % (N / 10);
                r = N - Rand() % (N / 10);
            } else {
                do {
                    l = Rand() % N + 1;
                    r = Rand() % N + 1;
                    if (l > r) swap(l, r);
                } while (r - l > N * 0.1);
            }
        }

        if (Ty % 10 == 1) {
            x = Rand() % A + 1;
            int ym = l == r ? A : (A - x) / (r - l);
            y = Rand() % (ym + 1);
        } else if (Ty % 10 == 2) {
            if (l == r) {
                y = Rand() % A + 1;
                for (x = 1; (x << 1) <= A && Rand() % 2 == 0; x <<= 1);
            } else {
                for (y = 1; 1ll * (y << 1) * (r - l) <= A && Rand() % 2 == 0; y <<= 1);
                x = Rand() % (A / y - (r - l)) + 1;
                x *= y;
                if (x + 1ll * y * (r - l) > A) y = 0;
            }
        } else {
            int t = Rand() % 2 ? X : Y;
            if (l == r) {
                y = Rand() % (A + 1);
                x = Rand() % (A / t) + 1;
                x *= t;
            } else {
                y = Rand() % max(1, A / t / (r - l)) + 1;
                x = Rand() % max(1, A / t / y - (r - l)) + 1;
                x *= t, y *= t;
                if (x + 1ll * y * (r - l) > A) y = 0;
            }
        }
        if (Yy == "y=0") y = 0;
        assert(1 <= x && 0 <= y);
        assert(x + 1ll * y * (r - l) <= A);
        fprintf(f, "%d %d %d %d\n", l, r, x, y);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1000, 1000, 11);
    gen_one(1000, 1000, 12);
    gen_one(1000, 1000, 13);
    gen_one(1000, 1000, 21);
    gen_one(1000, 1000, 22);
    gen_one(1000, 1000, 23);
    gen_one(1000, 1000, 31);
    gen_one(1000, 1000, 32);
    gen_one(1000, 1000, 33);
    gen_one(1000, 1000, 23, "y=0");
    gen_one(1000, 1000, 33, "y=0");

    sid = 2, pid = 0;
    gen_one(100000, 10, 11);
    gen_one(100000, 10, 12);
    gen_one(100000, 10, 13);
    gen_one(100000, 10, 21);
    gen_one(100000, 10, 22);
    gen_one(100000, 10, 23);
    gen_one(100000, 10, 31);
    gen_one(100000, 10, 32);
    gen_one(100000, 10, 33);
    gen_one(100000, 10, 23, "y=0");
    gen_one(100000, 10, 33, "y=0");

    sid = 3, pid = 0;
    gen_one(100000, 100000, 11, "y=0");
    gen_one(100000, 100000, 12, "y=0");
    gen_one(100000, 100000, 13, "y=0");
    gen_one(100000, 100000, 21, "y=0");
    gen_one(100000, 100000, 22, "y=0");
    gen_one(100000, 100000, 23, "y=0");
    gen_one(100000, 100000, 31, "y=0");
    gen_one(100000, 100000, 32, "y=0");
    gen_one(100000, 100000, 33, "y=0");

    sid = 4, pid = 0;
    gen_one(100000, 100000, 11);
    gen_one(100000, 100000, 12);
    gen_one(100000, 100000, 13);
    gen_one(100000, 100000, 21);
    gen_one(100000, 100000, 22);
    gen_one(100000, 100000, 23);
    gen_one(100000, 100000, 31);
    gen_one(100000, 100000, 32);
    gen_one(100000, 100000, 33);
    gen_one(100000, 100000, 23, "y=0");
    gen_one(100000, 100000, 33, "y=0");

    Rand.seed(123);
    sid = 0, pid = 1;
    gen_one(1000, 1000, 22);
    gen_one(100000, 100000, 13, "y=0");
    
    return 0;
}