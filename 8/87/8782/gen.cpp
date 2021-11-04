#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937_64 Rand(0x2333);
    for (int cid = 1; cid <= 10; cid ++) {
        string fn = to_string(cid) + ".in";
        FILE *f = fopen(fn.c_str(), "w");

        int N = min(pow(2.2, cid), 2000.0);
        int M = min(pow(3, cid), 4000.0);
        unsigned long long V = 1e18;
        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= M; i ++) {
            unsigned long long t = Rand() % V + 1;
            fprintf(f, "%lld\n", t);
        }
        fclose(f);
    }
    return 0;
}