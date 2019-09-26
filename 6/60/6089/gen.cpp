#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 20; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE *f = fopen(fn.c_str(), "w");

        unsigned long long n, k;
        for (int i = 1; i <= 5; i ++) {
            n = n << 12 ^ rand();
            k = k << 11 ^ rand();
        }
        n = n % 1000000000000000000ull + 1;
        if (T <= 5) {
            k = T + 1;
        } else if (T <= 10) {
            k = k % 1000000 + 2;
        } else if (T <= 15) {
            k = k % 10000000000ull + 2;
        } else {
            k = k % 1000000000000000000ull + 2;
        }
        fprintf(f, "%llu %llu\n", n, k);
        fclose(f);


        fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        system(fn.c_str());
    }
    return 0;
}