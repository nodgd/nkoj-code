#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    set<int> sn;
    for (int T = 1; T <= 10; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        int n = rand() << 15 | rand();
        if (T == 1) {
            n = -1 - n;
        } else if (T == 2) {
            n += 88;
        } else {
            n = n % 88 + 1;
            while (sn.count(n % 12)) {
                n = rand() << 15 | rand();
                n = n % 88 + 1;
            }
            sn.insert(n % 12);
        }
        fprintf(f, "%d\n", n);
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        system(fn.c_str());
    }
    return 0;
}