#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x95a);
int pid;
char fn[100];

int N, K;

int main() {
    for (pid = 1; pid <= 10; pid ++) {
        N = pid * 15;
        if (pid <= 5) {
            N -= Rand() % (N / 10);
        }
        K = N * (N + 1) / 2;
        K = min(K, 2000);
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d\n", N, K);
        fclose(f);
        sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
        system(fn);
    }
    return 0;
}