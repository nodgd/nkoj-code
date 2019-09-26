#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());

    for (int T = 1; T <= 10; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        int n = T <= 8 ? T : 8;
        set<int> s;
        fprintf(f, "%d\n", n);
        for (int i = 1; i <= n; i ++) {
            int x = rand() % 8, y;
            for (y = 0; rand() % 4 != 0 && y < 7; y ++);
            while (s.count(x << 3 | y)) {
                x = rand() % 8;
                for (y = 0; rand() % 4 != 0 && y < 7; y ++);
            }
            fprintf(f, "%d %d\n", x + 1, y + 1);
        }
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        system(fn.c_str());
    }
    return 0;
}