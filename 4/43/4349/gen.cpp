#include <bits/stdc++.h>

using namespace std;

int p[1 << 18 | 5];

int main() {
    srand(time(0));
    freopen("data/data20.in", "wb", stdout);
    int n = 18;
    int M = 1 << n - 1;
    printf("%d\n", n);
    for (int i = 1; i <= M; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        p[i] = p[j], p[j] = i;
    }
    for (int i = 1; i <= M; i ++) {
        // p[i] = i;
        printf("%d%c", p[i], i < M ? ' ' : '\n');
    }
    return 0;
}