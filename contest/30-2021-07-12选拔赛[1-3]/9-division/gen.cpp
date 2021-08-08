#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    auto almost_rand = [] (long long m) {
        long long n = 0;
        for (int i = 1; i <= 4; i ++) {
            n = n << 13 ^ rand();
        }
        n = m - n % (m / 5);
        return n;
    };
    for (int T = 1; T <= 10; T ++) {
        long long N, K;

        if (T <= 3) N = almost_rand(100);
        else if (T <= 5) N = almost_rand(1e6);
        else if (T <= 8) N = almost_rand(1e9);
        else N = almost_rand(1e12);
        if (T == 1) K = 1;
        else if (T == 2) K = N;
        else if (T == 3) K = almost_rand(40);
        else K = almost_rand(N * 0.2);
        
        static char fn[100];
        sprintf(fn, "data/%d.in", T);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%lld %lld\n", N, K);
        fclose(f);
    }
    return 0;
}