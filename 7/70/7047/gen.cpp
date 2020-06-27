#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 10; T ++) {
        int n, p, x;
        if (T <= 5) {
            p = (rand() << 15 | rand()) % 40000 + 1;
        } else if (T <= 9) {
            p = (rand() << 15 | rand()) % 10000000 + 1;
        } else {
            p = 2993 * 2993;
            x = 997;
        }
        if (T == 1 || T == 10) {
            n = x = 0;
        } else if (T > 3) {
            x = (rand() << 15 | rand()) % (p - 1) + 1;
            n = 1ll * x * x % p;
        } else {
            x = p;
            do {
                n = (rand() << 15 | rand()) % p;
                for (x = 0; x < p && 1ll * x * x % p != n; x ++);
            } while (x < p);
        }
        printf("%d %d : %d\n", n, p, x);

        string fn = "data/data" + to_string(T) + ".in";
        FILE *f = fopen(fn.c_str(), "w");
        fprintf(f, "%d %d\n", n, p);
        fclose(f);
        fn = "my-1.exe < data/data" + to_string(T) + ".in > data/data" + to_string(T) + ".out";
        system(fn.c_str());
    }
    return 0;
}