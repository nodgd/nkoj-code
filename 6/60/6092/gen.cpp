#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    typedef unsigned long long u64;
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 2; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE *f = fopen(fn.c_str(), "w");

        int N = 100000;
        fprintf(f, "%d\n", N);
        u64 A = 300000000000000ll;
        for (int i = 1; i <= N; i ++) {
            u64 a = 0;
            for (int j = 1; j <= 10; j ++) {
                a = a << 10 ^ rand();
            }
            a = A - a % (A / 20) + 1;
            fprintf(f, "%llu%c", a, i < N ? ' ' : '\n');
        }
        for (int i = 2; i <= N; i ++) {
            u64 a = 0;
            for (int j = 1; j <= 10; j ++) {
                a = a << 10 ^ rand();
            }
            a = A - a % (A / 20) + 1;
            fprintf(f, "%llu%c", a, i < N ? ' ' : '\n');
        }

        fclose(f);
        fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        system(fn.c_str());
    }
    return 0;
}