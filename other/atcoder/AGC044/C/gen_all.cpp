#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x44c);
int pid;
char fn[100];

const int MAX_N = 200000 + 5;

int N, T;
char a[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    a[T] = 0;
    fprintf(f, "%s\n", a);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen1(int N_, int T_ = 200000) {
    N = N_, T = T_;
    for (int i = 0; i < T; i ++) {
        a[i] = Rand() & 1 ? 'S' : 'T';
        if (i && Rand() % 50 > 0) {
            a[i] = 'S' ^ 'T' ^ a[i - 1];
        }
    }
    gen_write();
}
void gen2(int N_, char c) {
    N = N_, T = 200000;
    for (int i = 0; i < T; i ++) {
        a[i] = c;
    }
    c = 'S' ^ 'T' ^ c;
    for (int i = 1; i <= 100; i ++) {
        int j = Rand() % T;
        a[j] = c;
    }
    gen_write();
}

int main() {
    gen1(3), gen1(4), gen1(5);
    gen2(12, 'S'), gen2(12, 'R');
    gen1(10, 200000);
    gen1(11, 200000);
    gen1(12, 20000);
    gen1(12, 70000);
    gen1(12, 200000);
    return 0;
}