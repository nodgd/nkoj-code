#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 2; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE *f = fopen(fn.c_str(), "w");
        int n = 10000 - rand() % 1000;
        fprintf(f, "%d\n", n);
        for (int i = 1; i <= n; i ++) {
            int a = rand() << 15 | rand();
            if (rand() & 1) a = -1 - a;
            fprintf(f, "%d%c", a % 10001, i < n ? ' ' : '\n');
        }
        int m = 10;
        fprintf(f, "%d\n", m);
        for (int j = 1; j <= m; j ++) {
            int b = rand() % 5000 + 5001;
            for (int i = 1; i <= n; i ++) {
                int a = rand() << 15 | rand();
                if (rand() & 1) a = -1 - a;
                fprintf(f, "%d%c", a % b, i < n ? ' ' : '\n');
            }   
        }
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        system(fn.c_str());
    }
    return 0;
}