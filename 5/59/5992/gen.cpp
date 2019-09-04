#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    [&] () {
        int x = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 0; i < 1e9; i += rand());
    } ();

    int T = 0;
    sscanf(argv[1], "%d", &T);
    int CN = T < 2 ? 20 : T < 4 ? 200 : 2000;

    int N = CN - rand() % (CN / 5);
    for (int i = 0; i < 1e9; i += rand());
    int M = CN - rand() % (CN / 5);
    int A = 1393;
    int B = 393;
    do {
        A = rand() % (M / 50) + 1;
        B = rand() % (N / 50) + 1;
        auto gcd = [] (int a, int b) {
            while (b) {
                int t = a % b;
                a = b;
                b = t;
            }
            return a;
        };
        int t = gcd(A, B);
        A /= t;
        B /= t;
    } while (A * B < 1000);
    static char aaa[2005][2005];
    int s = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            aaa[i][j] = '1';
            if (rand() % 2 == 0) {
                aaa[i][j] = '0';
            }
        }
    }
    for (int k = 1; k <= CN / 5 && s < N * M / 2; k ++) {
        int a, b, l, u;
        int cp = min(N / B, M / A);
        int p = rand() % max(1, cp / 4) + 1;
        // p = (cp - 1 + p) / p;
        a = A * p;
        b = B * p;
        l = rand() % (M - a + 1);
        u = rand() % (N - b + 1);
        // printf("a = %d, b = %d, l = %d, u = %d\n", a, b, l, u);
        for (int i = u; i < u + b; i ++) {
            for (int j = l; j < l + a; j ++) {
                aaa[i][j] = '0';
            }
        }
        s += a * b;
    }
    
    string fn = "data/data" + to_string(T) + ".in";
    FILE* f = fopen(fn.c_str(), "w");
    fprintf(f, "%d %d\n", N, M);
    fprintf(f, "%d %d\n", A, B);
    for (int i = 1; i <= N; i ++) {
        aaa[i][M + 1] = '\n';
        aaa[i][M + 2] = 0;
        fprintf(f, "%s", aaa[i] + 1);
    }
    return 0;
}
