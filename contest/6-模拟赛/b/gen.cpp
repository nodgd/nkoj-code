#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    
    for (int T = 1; T <= 10; T ++) {
        string fn = "data/balance" + to_string(T) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        int N, M, K;
        if (T == 1) N = 3, M = 5, K = 3;
        else if (T == 2) N = 3, M = 5, K = 4;
        else if (T == 3) N = 2, M = 20, K = 6;
        else if (T == 4 || T == 5) N = rand() + 12345, M = 2, K = 1;
        else if (T == 6 || T == 7) N = rand() * 23 + 7654321, M = 3, K = 2;
        else {
            M = 10000000;
            M -= (rand() << 15 ^ rand()) % (M / 100);
            K = 10000000;
            K -= (rand() << 15 ^ rand()) % (K / 100);
            N = rand() % 233 + 1;
            K /= N;
            while (N * (K + 1) <= 10000000 && (rand() & 1)) {
                K ++;
            }
        }
        fprintf(f, "%d %d %d\n", N, M, K);
        fclose(f);

        fn = "my-2.exe < data/balance" + to_string(T) + ".in > data/balance" + to_string(T) + ".ans";
        system(fn.c_str());
    }
    return 0;
}