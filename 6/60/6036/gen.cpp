#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    for (int T = 0; T < 10; T ++) {
        string fn = "data/data" + to_string(T) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        
        int N = 50;
        fprintf(f, "%d\n", N);
        static int r[50 + 5];
        for (int i = 0; i < N; i ++) {
            int j = rand() % (i + 1) + 1;
            r[i] = r[j];
            r[j] = i;
        }
        for (int j = 0; j < N; j ++) {
            int i = r[j];
            int a0, a1, L;
            if (i / 10 < 2) {
                a0 = rand() % 100 + 1;
                a1 = rand() % 30 + 171;
            } else if (i / 10 < 3) {
                a0 = rand() % 200 + 1;
                a1 = a0;
            } else {
                a1 = rand() % 100 + 101;
                a0 = a1 - rand() % 20 - 1;
            }
            int k0 = a0 == a1 ? 100 : (3 * a0 + a1 - 2) / (4 * a1 - 4 * a0);
            int L0 = (4 * k0 + 3) * a0;
            if (i % 10 < 2) {
                L = rand() % (3 * a0 - 1) + 1;
            } else if (i % 10 < 4) {
                L = rand() % (3 * a1 - 3 * a0 + 1) + 3 * a0;
            } else if (i % 10 < 7) {
                L = (rand() << 15 | rand()) % L0 + 1;
            } else {
                L = rand() << 15 | rand();
            }
            int C = T < 4 ? 10000 : 1000000000;
            L = (L - 1) % C + 1;
            fprintf(f, "%d %d ", a0, a1);
            for (int j = 0; j < 2; j ++) {
                int b = rand() % 200 + 1;
                int c = rand() % 200 + 1;
                if (b > c) {
                    swap(b, c);
                }
                fprintf(f, "%d %d ", b, c);
            }
            fprintf(f, "%d\n", L);
        }
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(T) + ".in > data/data" + to_string(T) + ".ans";
        system(fn.c_str());
    }
    return 0;
}