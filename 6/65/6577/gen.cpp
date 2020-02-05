#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    int T = 20;
    for (int t = 1; t <= T; t ++) {
        i64 N = t <= 0.4 * T ? 1000 :
                t <= 0.6 * T ? 1000000000 :
                1000000000000000000ll;
        auto rand64 = [] () {
            i64 x = 0;
            for (int i = 1; i <= 5; i ++) {
                x = x << 15 ^ rand();
            }
            x = x >= 0 ? x : ~x;
            return x;
        };
        N -= rand64() % (N / 10) + 1;
        
        // FILE* f = fopen(("data/data" + to_string(t) + ".in").c_str(), "w");
        // fprintf(f, "%lld\n", N);
        // fclose(f);

        system(("my-1.exe < data/data" + to_string(t) + ".in > data/data" + to_string(t) + ".out").c_str());
    }
    return 0;
}