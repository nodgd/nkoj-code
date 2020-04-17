#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    int N_[] = {
        500, 625, 750, 875, 1000,
        50000, 62500, 75000, 87500, 100000
    };
    for (int T = 0; T < 10; T ++) {
        int N = N_[T];
        string fn = "data/data" + to_string(T + 1) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        int t = 0;
        for (int i = 1; i <= N; i ++) {
            if (rand() % 100 == 0) t ^= 1;
            if (t) fprintf(f, "%d", rand() % 10);
            else fprintf(f, "%d", i & 1 ? 0 : 9);
        }
        fprintf(f, "\n");
        fclose(f);
    }
    return 0;
}