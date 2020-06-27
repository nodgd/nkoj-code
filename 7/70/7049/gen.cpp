#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 10; T ++) {
        int N = T <= 3 ? 500 : T <= 5 ? 5000 : T <= 7 ? 50000 : 500000;
        int X = 1e9;
        int K = (rand() << 15 | rand()) % (X / (int) sqrt(N));
        int n = 1ll * N * K / X;
        int B = (rand() << 15 | rand()) % X;
        int A = B / n;
        A += (rand() << 15 | rand()) % (A / 4) - A * 0.03;
        printf("%d %d %d %d :: %.6lf\n", N, K, A, B, 1.0 * A * n / B);

        string fn = "data/data" + to_string(T) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        fprintf(f, "%d %d %d %d\n", N, K, A, B);
        set<int> s;
        for (int i = 1; i <= N; i ++) {
            int x;
            do {
                x = (rand() << 15 | rand()) % X + 1;
            } while (s.count(x));
            fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
            s.insert(x);
        }
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(T) + ".in > data/data" + to_string(T) + ".out";
        system(fn.c_str());
    }
    return 0;
}