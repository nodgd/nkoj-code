#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9384);
int pid;
char fn[100];

bool is_prime(int x) {
    if (x < 2) {
        return false;
    }
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

void gen_one(int N) {
    int P, p = 1e9;
    do {
        P = Rand() % p;
    } while (P < p * 0.1 || !is_prime(P));
    sprintf(fn, "data/%d.in", ++ pid);
    if (N == 1000000) {
        P = 999999001;
    }
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, P);
    fclose(f);
}

int main() {
    gen_one(100);
    gen_one(1000);
    gen_one(100000);
    gen_one(1000000);
    return 0;
}