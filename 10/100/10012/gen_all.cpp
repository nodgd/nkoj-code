#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x100a);
int sid, pid;
char fn[100];

typedef long long i64;
const int MAX_N = 290000 + 5;
const int MAX_P = 1000 + 5;
const i64 A = 4e14;

char is_prime[MAX_P];
int pn, prime[MAX_P];
void init() {
    int n = 100;
    for (int i = 2; i <= n; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
        }
        for (int j = 1; j <= pn && i * prime[j] <= n; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    prime[0] = 1;
}

int N, M;
i64 a[MAX_N], b[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%lld%c", a[i], i < N ? ' ' : '\n');
        assert(-A <= a[i] && a[i] <= A);
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%lld%c", b[i], i < N ? ' ' : '\n');
        assert(1 <= b[i] && b[i] <= A);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    f = fopen(fn, "r");
    i64 ans = -1;
    fscanf(f, "%lld", &ans);
    fclose(f);
    printf("%d-%02d.in/.out: ans=%lld\n", sid, pid, ans);
}
void gen_rand(int N_, int M_, int ty = 0) {
    N = N_, M = M_;
    if (sid != 7 && M > 1) M -= Rand() & 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (A << 1 | 1) - A;
    }

    for (int i = 1; i <= M; i ++) {
        int j = Rand() % (pn + 1);
        b[i] = prime[j];
        if (ty == 1) {
            b[i] = 1;
        } else if (ty == 2 && (i & 1)) {
            b[i] = 1;
        } else if (ty == 3 && (~i & 1)) {
            b[i] = 1;
        }
    }
    if (sid == 2) {
        b[1] = prime[Rand() % (pn + 1)];
        for (int i = 2; i <= M; i ++) {
            b[i] = b[i - 1];
        }
    } else if (sid == 3) {
        b[1] = 1;
        for (int i = 2; i <= M; i ++) {
            int j;
            do {
                j = Rand() % (pn + 1);
                b[i] = b[i - 1] * prime[j];
            } while (b[i] > A);
        }
    } else if (sid == 7) {
        for (int i = 2; i <= M; i += 2) {
            b[i] = b[i - 1];
        }
    }
    gen_write();
}
void gen_cons(int N_, int M_, int ty = 0) {
    N = N_, M = M_;
    if (sid != 7 && M > 1) M -= Rand() & 1;
    int c0 = 0;
    for (int i = 1; i <= N; i ++) {
        a[i] = 1;
        for (int j = 0; j < pn; j ++) {
            if (i >> j & 1) {
                a[i] = a[i] * prime[j];
                if (a[i] > A) a[i] = 0;
            }
        }
        if (a[i]) {
            i64 t;
            do {
                t = Rand() % (A / a[i]) + 1;
            } while (__gcd(t, a[i]) > 1);
            a[i] *= t;
            if (Rand() & 1) a[i] = -a[i];
        } else {
            c0 ++;
        }
    }
    if (!c0) {
        int i = Rand() % N + 1;
        a[i] = 0;
    }

    for (int i = 1; i <= M; i ++) {
        int j = Rand() % (pn + 1);
        b[i] = prime[j];
        if (ty == 1) {
            b[i] = 1;
        } else if (ty == 2 && (i & 1)) {
            b[i] = 1;
        } else if (ty == 3 && (~i & 1)) {
            b[i] = 1;
        }
    }
    if (sid == 2) {
        b[1] = prime[Rand() % (pn + 1)];
        for (int i = 2; i <= M; i ++) {
            b[i] = b[i - 1];
        }
    } else if (sid == 3) {
        b[1] = 1;
        for (int i = 2; i <= M; i ++) {
            int j;
            do {
                j = Rand() % (pn + 1);
                b[i] = b[i - 1] * prime[j];
            } while (b[i] > A);
        }
    } else if (sid == 7) {
        for (int i = 2; i <= M; i += 2) {
            b[i] = b[i - 1];
        }
    }
    gen_write();
}

int main() {
    init();

    sid = 1, pid = 0;
    gen_rand(20, 1);
    gen_rand(20000, 1);
    gen_rand(20000, 1, 1);
    gen_cons(20000, 1);
    gen_cons(20000, 1, 1);

    sid = 2, pid = 0;
    gen_rand(20000, 1);
    gen_rand(20000, 2);
    gen_rand(20000, 10);
    gen_rand(20000, 15);
    gen_rand(20000, 23, 1);
    gen_rand(20000, 29, 2);
    gen_rand(20000, 28, 3);
    gen_cons(20000, 10);
    gen_cons(20000, 15);
    gen_cons(20000, 21);
    gen_cons(20000, 25, 1);
    gen_cons(20000, 24, 1);
    gen_cons(20000, 40, 1);
    gen_rand(20000, 200000);
    gen_rand(20000, 200000);
    gen_cons(20000, 200000);
    gen_cons(20000, 200000);

    sid = 3, pid = 0;
    gen_rand(20000, 1);
    gen_rand(20000, 2);
    gen_rand(20000, 15);
    gen_rand(20000, 10, 1);
    gen_rand(20000, 22, 2);
    gen_rand(20000, 28, 3);
    gen_cons(20000, 32);
    gen_cons(20000, 30);
    gen_cons(20000, 21);
    gen_cons(20000, 25, 1);
    gen_cons(20000, 24, 1);
    gen_cons(20000, 40, 1);
    gen_rand(20000, 200000);
    gen_rand(20000, 200000);
    gen_cons(20000, 200000);
    gen_cons(20000, 200000);

    sid = 4, pid = 0;
    gen_rand(20000, 1);
    gen_rand(20000, 2);
    gen_rand(20000, 7);
    gen_rand(20000, 7);
    gen_rand(20000, 7, 1);
    gen_rand(20000, 7, 2);
    gen_rand(20000, 7, 3);
    gen_cons(20000, 2);
    gen_cons(20000, 3);
    gen_cons(20000, 7);
    gen_cons(20000, 7);
    gen_cons(20000, 7, 1);
    gen_cons(20000, 7, 2);
    gen_cons(20000, 7, 3);

    sid = 5, pid = 0;
    gen_rand(20000, 20);
    gen_rand(20000, 20);
    gen_rand(20000, 20, 1);
    gen_rand(20000, 20, 2);
    gen_rand(20000, 20, 3);
    gen_cons(20000, 20);
    gen_cons(20000, 20);
    gen_cons(20000, 20, 1);
    gen_cons(20000, 20, 2);
    gen_cons(20000, 20, 3);

    sid = 6, pid = 0;
    gen_rand(20000, 25);
    gen_rand(20000, 30);
    gen_rand(20000, 40);
    gen_rand(20000, 100);
    gen_rand(20000, 40, 1);
    gen_rand(20000, 50, 2);
    gen_rand(20000, 100, 3);
    gen_cons(20000, 25);
    gen_cons(20000, 30);
    gen_cons(20000, 40);
    gen_cons(20000, 100);
    gen_cons(20000, 40, 1);
    gen_cons(20000, 50, 2);
    gen_cons(20000, 100, 3);

    sid = 7, pid = 0;
    gen_rand(20000, 2);
    gen_rand(20000, 4);
    gen_rand(20000, 30, 1);
    gen_rand(20000, 35, 2);
    gen_rand(20000, 28, 3);
    gen_cons(20000, 2);
    gen_cons(20000, 4);
    gen_cons(20000, 21);
    gen_cons(20000, 25, 1);
    gen_cons(20000, 24, 1);
    gen_cons(20000, 40, 1);
    gen_rand(20000, 200000);
    gen_rand(20000, 200000);
    gen_cons(20000, 200000);
    gen_cons(20000, 200000);

    sid = 8, pid = 0;
    gen_rand(20000, 200000);
    gen_rand(20000, 200000);
    gen_cons(20000, 200000);
    gen_cons(20000, 200000);
    return 0;
}