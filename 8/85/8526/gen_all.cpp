#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(8526);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int n, m, k;
    do {
        if (pid & 1) {
            n = Rand() % N + 1;
            m = Rand() % N + 1;
            k = Rand() % N + 1;
        } else {
            m = N - Rand() % (N / 10);
            n = Rand() % N + 1;
            k = N - Rand() % (N / 5);
        }
        if (pid == 20) {
            m = N;
            n = N - Rand() % (N / 10);
        }
    } while (m < k || m > n + k);
    fprintf(f, "%d %d %d\n", n, m, k);
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(10);
    gen_one(20);
    gen_one(20);
    gen_one(50);
    gen_one(50);
    gen_one(200);
    gen_one(200);
    gen_one(500);
    gen_one(500);
    gen_one(1000);
    gen_one(1000);
    gen_one(2000);
    gen_one(2000);
    gen_one(3000);
    gen_one(3000);
    gen_one(5000);
    gen_one(5000);
    gen_one(5000);
    gen_one(5000);
    return 0;
}