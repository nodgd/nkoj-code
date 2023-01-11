#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10082);
int pid;
char fn[100];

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

void gen(int n, int ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int x = 0, a, b;
    long long y = 0;
    do {
        x = Rand() % (n >> 1) * 2 - 1;
    } while (is_prime(x) != ty);
    fprintf(f, "%d\n", x);
    fclose(f);

    if (x == 1) {
        y = 2;
    } else if (x == 3) {
        y = 9;
    } else if (x == 5) {
        y = 25;
    } else {
        for (a = 3; a < x; a += 2) {
            b = x + 1 - a;
            if (is_prime(a) && is_prime(b)) {
                break;
            }
        }
        y = 1ll * a * b;
        fprintf(stderr, "x=%d, a=%d,b=%d, y=%lld\n", x, a, b, y);
    }

    sprintf(fn, "data/%d.out", pid);
    f = fopen(fn, "w");
    fprintf(f, "%lld\n", y);
    fclose(f);
}

int main() {
    gen(1e3), gen(1e3);
    gen(1e7), gen(1e7);
    gen(1e9, 1), gen(1e9, 1);
    gen(1e9), gen(1e9);
    gen(1e9), gen(1e9);
    return 0;
}