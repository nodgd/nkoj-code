#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    set<long long> s;
    for (int T = 1; T <= 5; T ++) {
        long long Q, N, n;
        Q = T <= 3 ? 10 : 1e5;
        N = T == 1 ? 20 :
            T == 2 ? 2000 :
            T <= 4 ? 500000 :
            1e18;
        static char fn[100];
        sprintf(fn, "data/%d.in", T);
        FILE *f = fopen(fn, "wb");
        fprintf(f, "%d\n", Q);
        for (int i = 1; i <= Q; i ++) {
            do {
                n = 0;
                n = n << 15 | rand();
                n = n << 15 | rand();
                n = n << 15 | rand();
                n = n << 15 | rand();
                n = n % N + 1;
            } while (s.count(n));
            fprintf(f, "%lld\n", n);
            s.insert(n);
        }
        fclose(f);
    }
    return 0;
}