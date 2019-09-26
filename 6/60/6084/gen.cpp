#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 2; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE *f = fopen(fn.c_str(), "w");
        int n = 50 - rand() % 10;
        fprintf(f, "%d\n", n);
        for (int i = 1; i <= n; i ++) {
            int m = 50 - rand() % 10;
            fprintf(f, "%d\n", m);
            for (int j = 1; j <= m; j ++) {
                int p = 40 - rand() % 10;
                fprintf(f, "%d ", p);
                for (int k = 1; k <= p; k ++) {
                    int x = rand() % 1001;
                    fprintf(f, "%d%c", x, k < p ? ' ' : '\n');
                }
            }
        }
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        system(fn.c_str());
    }
    return 0;
}