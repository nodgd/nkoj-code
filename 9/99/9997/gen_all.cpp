#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9997);
int pid;
char fn[100];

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
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen(int N) {
    int P, A = 1e9;
    do {
        P = Rand() % A + 1;
    } while (P < N || !is_prime(P));
    gen_write(N, P);
    if (N >= 10) N --;
    do {
        P = Rand() % A + 1; 
    } while (P < N);
    gen_write(N, P);
    if (N <= 200) return;
    N --;
    P = Rand() % (N - 1) + 1;
    gen_write(N, P);
}

int main() {
    gen(1);
    gen(2);
    gen(11);
    gen(87);
    gen(292);
    gen(1474);
    gen(4396);
    gen(5000);
    return 0;
}