#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int T = 4;
    int N = 1000000;
    string fn = "data/data" + to_string(T) + ".in";
    FILE* f = fopen(fn.c_str(), "w");
    fprintf(f, "%d\n", N);
    static int a[1000000 + 50];
    int af = (rand() << 15 ^ rand()) + N / 4 * 4000;
    printf("af = %d\n", af);
    for (int i = 1, k = 0; i <= N; i ++) {
        a[i] = (rand() << 10 ^ rand()) << 10 ^ rand();
        a[i] = a[i] < 0 ? -1 - a[i] : a[i];
        if (i > N / 4) a[i] = af - i * 1000 + (rand() << 15 ^ rand()) % 1000;
        if (i == N / 4 * 2) {
            a[i] = a[i - 1] - (N / 4 * 1000);
            printf("a[N / 4 * 2] = %d a[i - 1] = %d\n", a[i], a[i - 1]);
        }
        if (i > N / 4 * 2) a[i] = a[i - 1] + rand() % 1000 + 1;
        if (i == N / 4 * 3) {
            a[i] = a[N / 4 * 2] - rand() % 1000 - 1;
            printf("a[N / 4 * 3] = %d a[i - 1] = %d\n", a[i], a[i - 1]);
        }
        if (i > N / 4 * 3) {
            if (k == 0) {
                k = rand() % 5 + 1;
                int t = a[i - 1] - rand() % 800 - 5000;
                for (int j = k - 1; j >= 0; j --) {
                    a[i + j] = t;
                    if (rand() % 100)
                        t -= rand() % 800;
                }
            } else {
                k --;
            }
        }
        fprintf(f, "%d\n", a[i], i < N ? ' ' : '\n');
    }
    printf("a[N] = %d\n", a[N]);
    return 0;
}