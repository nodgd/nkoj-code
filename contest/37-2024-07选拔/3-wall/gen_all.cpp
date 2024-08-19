#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(111);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    static set<int> sn;
    int n = N;
    while (sn.count(n)) {
        n = N - Rand() % (N / 10);
    }
    N = n;
    sn.insert(N);
    fprintf(f, "%d\n", N);
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(3);
    gen_one(4);
    gen_one(6);
    gen_one(7);
    gen_one(9);
    gen_one(10);
    gen_one(12);
    gen_one(13);

    for (int i = 1; i <= 4; i ++) gen_one(50);
    for (int i = 1; i <= 4; i ++) gen_one(500);
    for (int i = 1; i <= 4; i ++) gen_one(5000);
    for (int i = 1; i <= 5; i ++) gen_one(500000);
    return 0;
}