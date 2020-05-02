#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    for (int T = 7; T <= 10; T ++) {
        char fn[100];
        sprintf(fn, "data/data%d.in", T);
        freopen(fn, "w", stdout);
        int x = 1000000000;
        long long n = (rand() << 15 | rand()) % x + 1;
        long long m = (rand() << 15 | rand()) % x + 1;
        long long s;
        if (T == 7) {
            s = 0;
        } else if (T == 8) {
            s = (rand() << 15 | rand()) % (min(n, m) - 1) + 1;
        } else if (T == 9) {
            s = (rand() << 15 | rand()) % (max(n, m) - min(n, m) + 1) + min(n, m);
        } else {
            s = 1ll * max(n, m) * rand() + (rand() << 15 | rand());
        }
        printf("%lld %lld %lld\n", n, m, s);
        fclose(stdout);
    }
    return 0;
}