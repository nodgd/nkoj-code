#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 5; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE *f = fopen(fn.c_str(), "w");
        int n = 10000 - rand() % 1000;
        fprintf(f, "%d\n", n);
        static int a[10000 + 5], b[10000 + 5];
        int sa = 0;
        for (int i = 1; i <= n; i ++) {
            a[i] = rand() % 100 + 1;
        }
        for (int i = n; i >= 1; i --) {
            b[i] = rand() % min(max(sa, 10), 10000) + 1;
            sa += a[i];
        }
        for (int i = 1; i <= n; i ++) {
            fprintf(f, "%d %d\n", a[i], b[i]);
        }
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        system(fn.c_str());
    }
    return 0;
}