#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x101bb);
int pid;
char fn[100];

void gen_sample() {
    FILE *f;
    f =fopen("data/ex_3.in", "w");
    fprintf(f, "1919810 1919810\n");
    fclose(f);
    f = fopen("data/ex_4.in", "w");
    fprintf(f, "114 1919810\n");
    fclose(f);

    system("std.exe < data/ex_3.in > data/ex_3.out");
    system("std.exe < data/ex_4.in > data/ex_4.out");
}

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int n, m;
    if (pid == 1 || pid == 13) {
        n = Rand() % (N / 4) + N / 4;
        int l = n + 2, r = n * 2 + 1;
        m = Rand() % (r - l + 1) + l;
    } else if (5 <= pid && pid <= 8) {
        do {
            n = m = Rand() % N + 1;
        } while ((n & 1) ^ (pid == 5));
    } else if (9 <= pid && pid <= 12) {
        n = Rand() % (N - 1) + 1;
        m = n + 1;
    } else {
        do {
            n = Rand() % (int)sqrt(N) + 1;
            int k = N / n;
            int l = k * n, r = min(N, k * (n + 1));
            m = Rand() % (r - l + 1) + l;
        } while ((n & m & 1) ^ (pid == 2 || pid == 14));
    }
    if (~pid & 1) swap(n, m);
    fprintf(f, "%d %d\n", n, m);
    fclose(f);
    
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_sample();
    gen_one(5);
    gen_one(5);
    gen_one(5);
    gen_one(5);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e7);
    return 0;
}