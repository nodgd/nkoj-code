#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9997);
int pid;
char fn[100];

const int MAX_N = 2000 + 5;

int a[MAX_N];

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

void gen_write(int N, int P) {
    assert(1 <= N && N <= 5000);
    assert(10 <= P && P <= 1e9);
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, P);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_rand(int N) {
    int P, A = 1e9;
    do {
        P = Rand() % A + 1;
    } while (P < 10);
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    shuffle(a + 1, a + 1 + N, Rand);
    gen_write(N, P);
}
void gen_one(int N, int ty) {
    int P, A = 1e9;
    do {
        P = Rand() % A + 1;
    } while (P < 10);
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    if (ty) reverse(a + 1, a + 1 + N);
    gen_write(N, P);
}
void gen_all(int N) {
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    do {
        int P, A = 1e9;
        do {
            P = Rand() % A + 1;
        } while (P < 10);
        gen_write(N, P);
    } while (next_permutation(a + 1, a + 1 + N));
}

int main() {
    gen_all(1);
    gen_all(2);
    gen_all(3);
    gen_rand(11);
    gen_rand(87);
    gen_rand(292);
    gen_rand(418);
    gen_rand(693);
    gen_rand(991);
    gen_rand(1474);
    gen_rand(1936);
    gen_rand(1998);
    gen_rand(1999);
    gen_one(1999, 0);
    gen_one(1999, 1);
    gen_rand(2000);
    gen_rand(2000);
    gen_one(2000, 0);
    gen_one(2000, 1);
    return 0;
}