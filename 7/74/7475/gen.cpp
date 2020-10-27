#include <bits/stdc++.h>

using namespace std;

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (int i = 3; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 30; T ++) {
        int N = T <= 18 ? T : 19 + (T - 19 >> 1);
        int P;
        do {
            P = (rand() << 15 | rand()) % 1000000 + 1000000000;
        } while (!is_prime(P));
        printf("%d: %d %d\n", T, N, P);

        string fn = "data/data" + to_string(T) + ".in";
        FILE *f = fopen(fn.c_str(), "w");
        fprintf(f, "%d %d\n", N, P);
        fclose(f);
        fn = "std.exe < " + fn + " > data/data" + to_string(T) + ".out";
        system(fn.c_str());
    }
    return 0;
}