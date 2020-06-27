#include <bits/stdc++.h>

using namespace std;

int a[1 << 20];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 10; T ++) {
        int N, M;
        if (T <= 4) {
            N = M = 20;
        } else if (T <= 6) {
            N = M = 200;
        } else {
            N = M = 2000;
        }
        if (T <= 8) {
            if (rand() & 1) {
                N -= rand() % (N / 10);
            } else {
                M -= rand() % (M / 10);
            }
        }
        int X = 10000;
        int n = max(10, (int)pow(max(N, M), 0.6));
        for (int i = 1; i <= n; i ++) {
            a[i] = (rand() << 15 | rand()) % X + 1;
        }


        string fn = "data/data" + to_string(T) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= N; i ++) {
            int x = rand() % 4 ? a[rand() % n + 1] : (rand() << 15 | rand()) % X + 1;
            fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= M; i ++) {
            int x = rand() % 4 ? a[rand() % n + 1] : (rand() << 15 | rand()) % X + 1;
            fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
        }
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(T) + ".in > data/data" + to_string(T) + ".out";
        system(fn.c_str());
    }
    return 0;
}