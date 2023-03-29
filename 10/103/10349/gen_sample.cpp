#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x103b);
int pid = 2;
char fn[1000];

const int MAX_N = 200000 + 5;

int a[MAX_N];

void gen_perm(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    for (int i = 1; i <= N; i ++) a[i] = i;
    shuffle(a + 1, a + 1 + N, Rand);
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_rand(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int A = 1e9;
    for (int i = 1; i <= N; i ++) {
        if (i <= 10 || Rand() % (N / 20) == 0) {
            a[i] = Rand() % A + 1;
        } else {
            a[i] = a[Rand() % (i - 1) + 1];
        }
    }
    shuffle(a + 1, a + 1 + N, Rand);
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_rand(20);
    gen_perm(1000);
    gen_rand(1000);
    gen_rand(200000);
}