#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xa);
int pid;
char fn[100];

const int MAX_N = 100000 + 5;
int N, a[MAX_N];

void gen(int N_, int gg = 0) {
    N = N_;
    for (int i = 1; i <= N; i ++) a[i] = i;
    if (gg) {
        swap(a[1], a[N - 1]);
        if (N > 2) {
            shuffle(a + 2, a + N, Rand);
        }
    } else {
        shuffle(a + 1, a + 1 + N, Rand);
    }

    sprintf(fn, "data/%d.in", ++ pid);
    if (pid == 11) {
        sprintf(fn, "data/bubble2.in");
    }
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.ans", pid, pid);
    if (pid == 11) {
        sprintf(fn, "my-1.exe < data/bubble2.in > data/bubble2.ans");
    }
    system(fn);
}


int main() {
    gen(2, 1);
    gen(6);
    gen(10, 1);

    gen(333);
    gen(444);
    gen(555);

    gen(77777, 1);
    gen(88888, 1);
    gen(99999);
    gen(100000);

    gen(233);
    return 0;
}