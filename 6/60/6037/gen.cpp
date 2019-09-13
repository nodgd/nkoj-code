#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int T = 0; T < 20; T ++) {
        string fn = "data/data" + to_string(T) + ".in";
        FILE* f = fopen(fn.c_str(), "w");

        int C = T < 4 ? 20 : T < 8 ? 2000 : T < 14 ? 200000 : 2000000;
        int N = C - rand() % (C / 20);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d", rand() >> 5 & 1);
        }
        fprintf(f, "\n");
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(T) + ".in > data/data" + to_string(T) + ".ans";
        system(fn.c_str());
    }
    return 0;
}