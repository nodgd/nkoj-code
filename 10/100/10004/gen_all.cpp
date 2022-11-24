#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10004);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, A = 1e9, a[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}
int rand_prime(int ty = 1) {
    int x, X = 1e9;
    do {
        x = Rand() % X + 1;
    } while (x <= 2 || is_prime(x) != ty);
    return x;
}

void gen_rand(int n, int m) {
    N = n;
    for (int i = 1; i <= N; i ++) {
        a[i] = 0;
    }
    for (int i = 1, j; i <= m; i ++) {
        do {
            j = Rand() % N + 1;
        } while (a[j]);
        a[j] = (j & 1) == (pid & 1) ? 2 : rand_prime();
    }
    gen_write();
}
void gen_n_1() {
    gen_rand(1, 0);

    N = 1, a[1] = 1;
    gen_write();

    N = 1, a[1] = 2;
    gen_write();

    N = 1, a[1] = 5;
    gen_write();

    N = 1, a[1] = rand_prime();
    gen_write();

    N = 1, a[1] = rand_prime();
    gen_write();

    N = 1, a[1] = rand_prime(0);
    gen_write();
}
void gen_n_2() {
    gen_rand(2, 0);
    gen_rand(2, 2);

    N = 2, a[1] = 1, a[2] = 0;
    gen_write();
    N = 2, a[1] = 0, a[2] = 1;
    gen_write();
    N = 2, a[1] = 1, a[2] = 1;
    gen_write();

    N = 2, a[1] = 2, a[2] = 0;
    gen_write();
    N = 2, a[1] = 0, a[2] = 2;
    gen_write();

    N = 2, a[2] = 0;
    do {
        a[1] = Rand() % A + 1;
    } while (a[1] < 3 || a[1] + 2 > A || !is_prime(a[1]) || is_prime(a[1] + 2));
    gen_write();

    N = 2, a[2] = 0;
    do {
        a[1] = Rand() % A + 1;
    } while (a[1] < 3 || a[1] + 2 > A || !is_prime(a[1]) || is_prime(a[1] + 2));
    swap(a[1], a[2]);
    gen_write();

    N = 2, a[2] = 0;
    do {
        a[1] = Rand() % A + 1;
    } while (a[1] < 3 || a[1] + 2 > A || !is_prime(a[1]) || !is_prime(a[1] + 2));
    gen_write();

    N = 2, a[2] = 0;
    do {
        a[1] = Rand() % A + 1;
    } while (a[1] < 3 || a[1] + 2 > A || !is_prime(a[1]) || !is_prime(a[1] + 2));
    swap(a[1], a[2]);
    gen_write();
}
void gen_n_3() {
    gen_rand(3, 0);
    gen_rand(3, 3);
    gen_rand(3, 3);

    N = 3;
    for (int s = 0; s < 8; s ++) {
        for (int i = 1; i <= N; i ++) {
            a[i] = 2 + (i == 2);
            if (s >> i - 1 & 1) a[i] = 0;
        }
        gen_write();
    }

    N = 3, a[1] = 0, a[2] = 2, a[3] = 0;
    gen_write();
    
    N = 3, a[1] = 0, a[2] = rand_prime(), a[3] = 0;
    gen_write();
}

int main() {
    int n;

    sid = 1, pid = 0;
    gen_n_1();
    gen_n_2();
    gen_n_3();

    sid = 2, pid = 0;
    n = 4;
    gen_rand(n, n), gen_rand(n, 1), gen_rand(n, 0);
    n = 10;
    gen_rand(n, n), gen_rand(n, 2), gen_rand(n, 0);

    sid = 3, pid = 0;
    n = 500;
    gen_rand(n, n), gen_rand(n, 4), gen_rand(n, 0);
    
    sid = 4, pid = 0;
    n = 100000;
    gen_rand(n, n), gen_rand(n, 1), gen_rand(n, 0);

    return 0;
}