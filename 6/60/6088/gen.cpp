#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 5; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE *f = fopen(fn.c_str(), "w");

        int n = T * 200 - rand() % 50;
        fprintf(f, "%d\n", n);
        fclose(f);


        // fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        // system(fn.c_str());
    }
    return 0;
}