#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 10; T ++) {
        int N, K, S;
        N = T <= 6 ? 10 : 100000;
        N = N - (rand() << 15 | rand()) % (N / 3);
        K = T == 10 ? 0 : T % 3 ? (rand() << 15 | rand()) % (N + 1) : N;
        S = T <= 3 ? 10 : 1000000000;
        S = T & 1 ? S : (rand() << 15 | rand()) % S + 1;
        char fn[100];
        sprintf(fn, "data/data%d.in", T);
        freopen(fn, "w", stdout);
        printf("%d %d %d\n", N, K, S);
        fclose(stdout);
    }
    return 0;
}