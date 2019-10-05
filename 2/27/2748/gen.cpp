#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int T = 1; T <= 2; T ++) {
        string fn = "data/data" + to_string(T) + ".in";
        FILE* f = fopen(fn.c_str(), "w");

        int N = 1000;
        int M = 100000;
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int x = (rand() << 15 | rand()) % (M + 1);
            int y = (rand() << 15 | rand()) % (M + 1);
            fprintf(f, "%d %d\n", x, y);
        }
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(T) + ".in > data/data" + to_string(T) + ".out";
        system(fn.c_str());
    }
    return 0;
}