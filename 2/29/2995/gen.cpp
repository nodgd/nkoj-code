#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 6;
    int L = 10;
    printf("%d 0\n", N);
    for (int i = 2; i <= N; i ++) {
        int fa = i - 1;
        int s = rand() % (L / 5) + 1;
        int p = rand() % L + 1;
        int q = rand() % L + 1;
        int l = rand() % L + 1;
        l = max(l, s);
        printf("%d %d %d %d %d\n", fa, s, p, q, l);
    }
    return 0;
}