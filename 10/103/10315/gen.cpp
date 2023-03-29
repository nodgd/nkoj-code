#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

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

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        
        Rand.seed(x);
    }

    int T = 200, P;
    int P_ = 1e9;
    do {
        P = P_ - Rand() % (P_ / 10);
    } while (!is_prime(P));
    printf("%d %d\n", P, T);

    set<int> s;
    for (int tid = 1; tid <= T; tid ++) {
        int x;
        do {
            x = Rand() % (P - 1) + 1;
            if (tid == 1) x = 1;
            if (tid == 2) x = P - 1;
        } while (s.count(x));
        s.insert(x);
        printf("%d\n", x);
    }
    return 0;
}