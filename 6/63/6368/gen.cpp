#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    static int N_[] = {0,
        10, 10, 80, 100, 100,
        300, 400, 450, 500, 500,
        50,
    };
    const int MAX_N = 505;
    static int e[MAX_N][MAX_N];
    for (int T = 11; T <= 11; T ++) {
        string fn = "data" + to_string(T) + ".in";
        int N = N_[T];
        int M = N * (N - 1) / 2;
        int Z = 1000000;
        M -= (rand() << 15 ^ rand()) % (M / 2);
        FILE* f = fopen(fn.c_str(), "w");
        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= M; i ++) {
            int x, y, z;
            do {
                x = rand() % N + 1;
                y = rand() % N + 1;
            } while (x == y || e[x][y] == T);
            z = (rand() << 15 ^ rand()) % Z + 1;
            e[x][y] = T;
            e[y][x] = T;
            fprintf(f, "%d %d %d\n", x, y, z);
        }
        fclose(f);
        fn = "my-1.exe < " + fn + " > data" + to_string(T) + ".ans";
        system(fn.c_str());
    }
    return 0;
}