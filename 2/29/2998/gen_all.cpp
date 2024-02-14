#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(2998);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N];

void gen_one(int N_, int M_, int A) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    if (N <= 2000 && M <= 2000) {
        int &t = Rand() & 1 ? N : M;
        t -= Rand() % (t / 100);
    }
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = Rand() % N + 1;
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        int k = Rand() % (r - l + 1) + 1;
        int p = Rand() % N + 1;
        int x = Rand() % A + 1;
        if (op == 1) {
            x = a[l - 1 + k];
            fprintf(f, "%d %d %d %d\n", op, l, r, x);
        } else if (op == 2) {
            fprintf(f, "%d %d %d %d\n", op, l, r, k);
        } else if (op == 3) {
            fprintf(f, "%d ")

        }
        
    }





}

int main() {
    gen_one(50, 50);
    gen_one(2000, 2000);
    gen_one(1e5, 1e5, 100);
    gen_one(1e5, 1e5, 1e9);
    return 0;
}