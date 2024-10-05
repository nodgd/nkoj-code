#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11593);
int pid;
char fn[1000];

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return 0;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return 0;
        }
    }
    return 1;
}

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int P = 1e9;
    do {
        P = Rand() % 1010000000 + 1;
    } while (P < 1e8 || !is_prime(P));

    fprintf(f, "%d %d\n", N, P);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1);
    gen_one(2);
    gen_one(3);
    gen_one(5);
    gen_one(10);
    
    gen_one(23);
    gen_one(69);
    gen_one(349);
    gen_one(751);
    gen_one(800);
    return 0;
}