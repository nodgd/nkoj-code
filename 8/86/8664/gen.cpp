#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
i64 rand64() {
    i64 x = 0;
    for (int i = 0; i < 4; i ++) {
        x = x << 15 ^ rand();
    }
    return x;
}

int main() {
    srand(122345);
    for (int i = 0; i < 1e9; i += rand());

    const i64 N[6] = {0, (i64)1e3, (i64)1e6, (i64)1e9, (i64)1e18};
    vector<i64> n[6];
    static char fn[100];

    for (int i = 1; i <= 25; i ++) {
        sprintf(fn, "old/01-%03d.txt", i);
        FILE *f = fopen(fn, "r");
        i64 x;
        if (f) {
            fscanf(f, "%lld", &x);
            fclose(f);
            int j = lower_bound(N + 1, N + 1 + 4, x) - N;
            n[j].push_back(x);
        }
    }
    
    for (int j = 1; j <= 4; j ++) {
        for (i64 x; n[j].size() % 10; n[j].push_back(x)) {
            do {
                x = rand64() % N[j] + 1;
                for (auto y: n[j]) {
                    if (x == y) {
                        x = 0;
                        break;
                    }
                }
            } while (!x);
        }
    }
    
    for (int j = 1; j <= 4; j ++) {
        for (int i = 0; i < (int) n[j].size(); i ++) {
            sprintf(fn, "data/%02d-%03d.in", j, i);
            FILE *f = fopen(fn, "w");
            fprintf(f, "%lld\n", n[j][i]);
            fclose(f);

            sprintf(fn, "data/%02d-%03d.out", j, i);
            f = fopen(fn, "w");
            fprintf(f, "%lld\n", n[j][i]);
            fclose(f);
        }
    }
}