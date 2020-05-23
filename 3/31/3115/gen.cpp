#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    for (int T = 1; T <= 16; T ++) {
        string fn = "data/data" + to_string(T) + ".in";
        FILE* fo = fopen(fn.c_str(), "w");
        int N = 100000;
        int K = min(T - 1, 10);
        int X = 1000000000;
        int F = 10000;
        fprintf(fo, "%d %d\n", N, K);
        set<int> s;
        for (int i = 1; i <= N; i ++) {
            int x, r, f;
            do {
                x = (rand() << 15 | rand()) % X + 1;
                r = (rand() << 15 | rand()) % X + 1;
                for (; r > 1 && rand() % 3; r >>= 1);
                f = (rand() << 15 | rand()) % F + 1;
            } while (s.count(x));
            fprintf(fo, "%d %d %d\n", x, r, f);
            s.insert(x);
        }
        fclose(fo);
    }
    return 0;
}