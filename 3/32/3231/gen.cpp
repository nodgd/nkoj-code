#include <bits/stdc++.h>

using namespace std;

int a[200000 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int N_[] = {0, 
        100, 150, 200,
        1000, 1500, 2000,
        100000, 150000, 200000, 200000,
    };
    for (int T = 1; T <= 10; T ++ ){
        char fn[100];
        sprintf(fn, "data/data%d.in", T);
        freopen(fn, "w", stdout);
        int N = N_[T];
        printf("%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int j = (rand() >> 15 | rand()) % i + 1;
            a[i] = a[j];
            a[j] = i;
        }
        for (int i = 2; i <= N; i ++) {
            int j = i >> 1;
            if (i > N * 0.25) j = i - 1 - rand() % 5;
            if (i > N * 0.50) j = N * 0.5 - rand() % 5;
            if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
            printf("%d %d\n", a[i], a[j]);
        }
        fclose(stdout);
    }
    return 0;
}