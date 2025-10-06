#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12231);
int pid;
char fn[1000];

bool is_prime(int p) {
    if (p < 2 || p > 2 && (~p & 1)) {
        return false;
    }
    for (int i = 3; i * i <= p; i += 2) {
        if (p % i == 0) {
            return false;
        }
    }
    return true;
}

void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    static set<int> sn;
    int N = N_, P = 1e9;
    for (; sn.count(N); N = N_ - Rand() % (N_ / 10));
    sn.insert(N);
    for (; !is_prime(P); P = (int)1e9 - Rand() % (int)9e8);

    fprintf(fin, "%d %d\n", N, P);
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1);
    gen_one(2);
    gen_one(3);
    gen_one(4);
    gen_one(5);

    gen_one(10);
    gen_one(20);
    gen_one(30);
    gen_one(40);
    gen_one(50);

    gen_one(100);
    gen_one(100);
    gen_one(100);
    gen_one(100);
    gen_one(100);

    gen_one(500);
    gen_one(500);
    gen_one(500);
    gen_one(500);
    gen_one(500);

    return 0;
}