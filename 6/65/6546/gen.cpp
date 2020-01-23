#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 20; T ++) {
        char fn[100];
        sprintf(fn, "data/data%d.in", T);
        freopen(fn, "w", stdout);
        int N = 100000;
        int C = 1000000000;
        if (T <= 10) N = rand() % 20 + 1, C = rand() % 5 + 1;
        else if (T <= 18) N = rand() % 1000 + 1, C = N;
        printf("%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int a = (rand() << 15 | rand()) % C + 1;
            printf("%d%c", a, i < N ? ' ' : '\n');
        }
        fclose(stdout);

        sprintf(fn, "my-1.exe < data/data%d.in > data/data%d.out", T, T);
        system(fn);
    }
    return 0;
}