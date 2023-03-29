#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10315);
int pid;
char fn[1000];

int qx[233];

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

void gen_one(int P_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 200, P;
    do {
        P = P_ - Rand() % (P_ / 10);
    } while (!is_prime(P));
    fprintf(f, "%d %d\n", P, T);

    set<int> s;
    for (int tid = 1; tid <= T; tid ++) {
        int x;
        do {
            x = Rand() % (P - 1) + 1;
            if (tid == 1) x = 1;
            if (tid == 2) x = P - 1;
        } while (s.count(x));
        s.insert(x);
        qx[tid] = x;
    }
    shuffle(qx + 1, qx + 1 + T, Rand);
    for (int tid = 1; tid <= T; tid ++) {
        fprintf(f, "%d\n", qx[tid]);
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e3);
    gen_one(1e3);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e8);
    gen_one(1e8);
    gen_one(1e9);
    gen_one(1e9);
}