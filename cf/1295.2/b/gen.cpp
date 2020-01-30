#include <bits/stdc++.h>

using namespace std;

char s[100000 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int T = 100;
    int N = 100000;
    int X = 1000000000 + 1;
    printf("%d\n", T);
    while (T -- && N) {
        int n = N / T;
        n = min(N, n);
        n -= rand() % (n / 10);
        int x = ((rand() << 15 ^ rand()) << 15 ^ rand()) % X;
        printf("%d %d\n", n, x);
        int k = rand() & 1;
        for (int i = 1; i <= n; i ++) {
            printf("%d", rand() % 3 <= k);
        }
        printf("\n");
        N -= n;
    }
    return 0;
}