#include <bits/stdc++.h>

using namespace std;

int main(int argc, char** argv) {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    assert(argc == 2);
    const int MAX_N = 200 + 5;
    static int T, N, A, MX, n;
    static int x[MAX_N], y[MAX_N];
    static int sx[MAX_N], sy[MAX_N];
    sscanf(argv[1], "%d", &T);
    if (T == 1) N = 3;
    else if (T == 2) N = 4;
    else if (T == 3) N = 10;
    else if (T <= 5) N = 50 - (5 - T) * 10;
    else N = 200 - (10 - T) * 10;
    MX = 1000000;

    if (T == 0) N = 50;
    n = N * 0.7;
    for (int i = 1; i <= n; i ++) {
        sx[i] = (rand() << 15 ^ rand()) % MX + 1;
        sy[i] = (rand() << 15 ^ rand()) % MX + 1;
    }

    auto cross = [&] (int i, int j, int k) {
        return 1ll * (x[j] - x[i]) * (y[k] - y[i]) - 1ll * (y[j] - y[i]) * (x[k] - x[i]);
    };

    for (int i = 1; i <= N; i ++) {
        while (true) {
            x[i] = sx[rand() % n + 1];
            y[i] = sy[rand() % n + 1];
            bool ok = true;
            for (int j = 1; j < i; j ++) {
                if (x[i] == x[j] && y[i] == y[j]) {
                    ok = false;
                    break;
                }
            }
            for (int j = 1; j < i; j ++) {
                for (int k = 1; k < j; k ++) {
                    if (cross(i, j, k) == 0) {
                        ok = false;
                        break;
                    }
                }
            }
            if (ok) {
                break;
            }
        }
    }
    if (T == 6 || T == 7) {
        A = 1e9;
        for (int i = 1; i <= N; i ++) {
            A = A > x[i] ? x[i] : A;
        }
    } else {
        A = x[rand() % N + 1];
    }
    
    string fn = "data/np" + to_string(T) + ".in";
    FILE* f = fopen(fn.c_str(), "w");
    fprintf(f, "%d %d\n", N, A);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", x[i], y[i]);
    }
    fclose(f);
    fn = "my-1.exe < data/np" + to_string(T) + ".in > data/np" + to_string(T) + ".out";
    system(fn.c_str());
    return 0;
}