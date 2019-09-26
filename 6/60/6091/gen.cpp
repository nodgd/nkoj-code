#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 5; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE *f = fopen(fn.c_str(), "w");

        int N = 100000 - rand() % 1000;
        fprintf(f, "%d\n", N);
        static int x[100000 + 5], y[100000 + 5], z[100000 + 5];
        vector<int> s;
        auto gen = [&] (int a[]) {
            static int b[100000 + 5];
            for (int i = 1; i <= N; i ++) {
                a[i] = (rand() << 15 | rand()) % (1000000000 + 1);
                b[i] = a[i];
            }
            sort(b + 1, b + 1 + N);
            for (int i = 1; i < N; i ++) {
                s.push_back(b[i + 1] - b[i]);
            }
        };
        gen(x);
        gen(y);
        gen(z);
        sort(s.begin(), s.end());
        int F;
        if (T == 1) {
            F = s[s.size() / 10];
        } else if (T == 2) {
            F = s[s.size() / 2];
        } else if (T == 3) {
            F = s[233];
        } else if (T == 4) {
            F = s[s.size() - rand()];
        } else if (T == 5) {
            F = 1000000000;
            F -= (rand() << 15 | rand()) % (F / 5);
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d %d %d\n", x[i], y[i], z[i]);
        }
        fprintf(f, "%d\n", F);




        fclose(f);
        fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        system(fn.c_str());
    }
    return 0;
}