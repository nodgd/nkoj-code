#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x99c);
int sid, pid;
char fn[1000];

const int MAX_N = 5000 + 5;

void gen(int N, int K) {
    if (K == 1) return;
    assert(1 <= N && N <= 5000);
    assert(2 <= K <= 25);
    assert(K <= N);
    int C = 998244353;
    C = Rand() % (C - 2) + 2;
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d %d\n", N, K, C);
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    for (int n = 1; n <= 4; n ++) {
        for (int k = 1; k <= n; k ++) {
            gen(n, k);
        }
    }
    for (int k = 1; k <= 12; k ++) {
        gen(12, k);
    }

    sid = 2, pid = 0;
    gen(2, 2);
    gen(3, 2);
    gen(4, 2);
    gen(5, 2);
    gen(123, 2);
    gen(666, 2);
    gen(2333, 2);
    gen(4999, 2);
    gen(5000, 2);

    sid = 3, pid = 0;
    gen(3, 3);
    gen(4, 3);
    gen(5, 3);
    gen(6, 3);
    gen(7, 3);
    gen(592, 3);
    gen(1952, 3);
    gen(4999, 3);
    gen(5000, 3);

    sid = 4, pid = 0;
    gen(1, 1);
    gen(69, 1);
    gen(5000, 1);
    gen(4, 4);
    gen(5, 4);
    gen(6, 4);
    gen(7, 4);
    gen(711, 4);
    gen(1639, 4);
    gen(4997, 4);
    gen(5000, 4);

    sid = 5, pid = 0;
    gen(8, 8);
    for (int i = 0; i < 6; i ++) {
        int n = Rand() % 500 + 10;
        int k = 8 + i / 2;
        gen(n, k);
    }
    for (int i = 0; i < 12; i ++) {
        int n = 5000 - Rand() % 1000;
        int k = 8 + i / 4;
        gen(n, k);
    }
    gen(5000, 10);

    sid = 6, pid = 0;
    gen(100, 1);
    gen(100, 2);
    gen(25, 25);
    gen(92, 5);
    gen(97, 16);
    gen(89, 18);
    gen(94, 21);
    gen(99, 23);
    gen(100, 25);

    sid = 7, pid = 0;
    gen(1000, 1);
    gen(1000, 2);
    gen(1000, 3);
    gen(1000, 4);
    gen(992, 5);
    gen(997, 16);
    gen(839, 13);
    gen(934, 23);
    gen(979, 19);
    gen(1000, 25);
    
    sid = 8, pid = 0;
    gen(5000, 1);
    gen(5000, 2);
    gen(1992, 5);
    gen(1993, 25);
    gen(4997, 16);
    gen(3839, 10);
    gen(4539, 20);
    gen(4234, 23);
    gen(4979, 25);
    gen(5000, 25);
    
    return 0;
}