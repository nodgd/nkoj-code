#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 50; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE *f = fopen(fn.c_str(), "w");

        int A = 100000000 + 1, a, b, c;
        a = (rand() << 15 | rand()) % A;
        b = (rand() << 15 | rand()) % A;
        c = (rand() << 15 | rand()) % A;
        if (T % 4 == 2) {
            c = 0;
            if (T % 8 == 2) {
                b = a / 3;
                a = b * 3;
            }
        }
        fprintf(f, "%d %d %d\n", a, b, c);
        fclose(f);


        fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        system(fn.c_str());
    }
    return 0;
}