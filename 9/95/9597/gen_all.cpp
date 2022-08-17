#include <bits/stdc++.h>

using namespace std;

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2)  {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    mt19937 Rand(0x95c);
    FILE *f = fopen("1.in", "w");
    int T = 40;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N, M;
        if (tid <= 10) {
            N = tid * 10 - Rand() % 10;
            M = Rand() % (40 - 1) + 2;
        } else if (tid <= 20) {
            N = (tid - 10) * 1000  - Rand() % 1000;
            do {
                M = Rand() % (40 - 1) + 2;
            } while (!is_prime(M));
        } else if (tid <= 30) {
            N = (tid - 10) * 1000000  - Rand() % 1000000;
            do {
                M = Rand() % (40 - 1) + 2;
            } while (!is_prime(M));
        } else {
            N = 1e9;
            if (tid < T) {
                N -= Rand() % (N / 2);
            }
            do {
                M = 40 - Rand() % 20;
            } while (!is_prime(M));
        }
        fprintf(f, "%d %d\n", N, M);
    }
    return 0;
}