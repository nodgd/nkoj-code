#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(9617);
char fn[100];

int main() {
    for (int i = 1; i <= 10; i ++) {
        long long N = pow(10, i + 2);
        N = min(N, (long long)1e11);
        if (i <= 9) {
            N -= Rand() % (N / 10);
        }
        sprintf(fn, "%d.in", i);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%lld\n", N);
        fclose(f);
    }
    return 0;
}