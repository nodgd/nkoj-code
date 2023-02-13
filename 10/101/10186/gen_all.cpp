#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1019b);
int pid;
char fn[1000];

const int MAX_N = 80000 + 5;

int N, M;
int a[MAX_N];

void gen_one(int N_, int M_, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    int B = sqrt(N);
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = i % B * N / (B - 1);
        x = max(x, 3);
        x -= Rand() % (x / 3);
        a[i] = min(max(x, 1), N);
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = Rand() % 2 + 1;
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        int x;
        if (op == 1) {
            x = (M + 1ll - i) * N / M;
            x = max(x, 3);
            x -= Rand() % (x / 3);
        } else {
            if (Rand() % 3 == 1) {
                x = (r - l + 1ll) * (M - i + 1ll) / M;
                x = max(x, 3);
                x += Rand() % (x / 3) - Rand() % (x / 3);
                x = min(max(x, 1), r - l + 1);
            } else {
                x = Rand() % (r - l + 1) + 1;
            }
        }
        fprintf(f, "%d %d %d %d\n", op, l, r, x);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2000, 2000, "");
    gen_one(50000, 50000, "");
    gen_one(80000, 80000, "k=1");
    gen_one(80000, 80000, "");

    pid = 100;
    gen_one(20, 20, "");
    gen_one(50000, 50000, "");
    return 0;
}