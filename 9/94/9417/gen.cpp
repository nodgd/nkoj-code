#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9417);
int pid;
char fn[100];

const int MAX_N = 50000 + 5;
int N, M, A;
int a[MAX_N];

void gen() {
    M -= Rand() % (M / 5);
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
}

int main() {
    N = 10, A = 10, M = 20;
    gen();
    N = 20, A = 100, M = 400;
    gen();

    N = 50000, M = 1e9, A = 1e9;
    gen();
    A = 1e8;
    gen();
    A = 1e6;
    gen();
    A = 1e5;
    gen();
    
    return 0;
}