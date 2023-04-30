#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10440);
int pid;
char fn[1000];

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

void gen_one(int n, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static set<int> sn;
    if (n > 10 && Ty == 0) {
        int m = 0;
        do {
            m = n -  Rand() % (n / 10) + 1;
        } while (sn.count(m));
        n = m;
    }
    sn.insert(n);
    int p;
    do {
        p = Rand() % 1000000000 + 1;
    } while (p < 1e8 || !is_prime(p));

    fprintf(f, "%d %d\n", n, p);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1);
    gen_one(2);
    gen_one(3);
    gen_one(4);
    gen_one(5);
    gen_one(6);
    gen_one(7);
    gen_one(8);
    gen_one(9);
    gen_one(10);

    gen_one(1e2);
    gen_one(1e2);
    gen_one(1e2);
    gen_one(3e3);
    gen_one(3e3);
    gen_one(3e3);
    gen_one(3e5);
    gen_one(3e5);
    gen_one(3e5);
    gen_one(3e5, 1);
}
