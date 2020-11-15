#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, a[MAX_N];

int main() {
    srand(time(0));
    for (int T = 1; T <= 10; T ++) {
        N = T <= 2 ? 2000 :
            100000;
        for (int i = 1; i <= N * 2 - 1; i ++) {
            int j = (rand() << 15 | rand()) % i + 1;
            a[i] = a[j], a[j] = i;
        }
        if (T == 3) {
            sort(a + 1, a + 1 + N * 2 - 1, greater<int>());
        } else if (T == 4 || T == 5) {
            int k = N + rand() - rand();
            k = max(1, min(k, N * 2 - 1));
            sort(a + 1, a + 1 + k);
            sort(a + k, a + 1 + N * 2 - 1, greater<int>());
        } else if (T == 2 || T >= 8) {
            for (int i = 1; i <= 20; i ++) {
                int k = (rand() << 15 | rand()) % (N - 15) + 1;
                int len = rand() % 10 + 3;
                len = min(len, N - k + 1);
                if (rand() % 2) {
                    sort(a + k, a + k + len);
                } else {
                    sort(a + k, a + k + len, greater<int>());
                }
            }
        }

        string fn = "data/data" + to_string(T) + ".in";
        FILE *f = fopen(fn.c_str(), "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N * 2 - 1; i ++) {
            fprintf(f, "%d%c", a[i], i < N * 2 - 1 ? ' ' : '\n');
        }
        fclose(f);
    }
    return 0;
}