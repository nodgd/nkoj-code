#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data1.in", "w", stdout);
    int N = 100000;
    int M = 100000;
    int P = 10000000;
    printf("%d %d\n", M, N);
    for (int i = 1; i <= M; i ++) {
        int s = (rand() << 15 | rand()) % N + 1;
        int e = (rand() << 15 | rand()) % N + 1;
        if (s > e) swap(s, e);
        int p = (rand() << 15 | rand()) % P + 1;
        printf("%d %d %d\n", s, e, p);
    }
    static int x[100000 + 5];
    for (int i = 1; i <= N; i ++) {
        int j = (rand() % 15 | rand()) % i + 1;
        x[i] = x[j];
        x[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int a = (rand() % 15 | rand()) % (N + 1);
        int b = (rand() % 15 | rand()) % (N + 1);
        int c = N;
        printf("%d %d %d %d\n", x[i], a, b, c);
    }
    return 0;
}