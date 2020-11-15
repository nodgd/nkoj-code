#include <bits/stdc++.h>

using namespace std;

int a[300 + 5];

int main(int argc, char* argv[]) {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    int T = atoi(argv[1]);
    static char buf[100];
    sprintf(buf, "data/data%d.in", T);
    freopen(buf, "w", stdout);
    int N = T <= 8 ? 15 :
            T <= 16 ? 80 :
            250;
    int M = T <= 4 ? 15 :
            T <= 8 ? 80 :
            T <= 12 ? 15 :
            T <= 16 ? 80 :
            250;
    for (int i = 1; i <= N; i ++) {
        a[i] = rand() % 233 % 3;
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int l = rand() % N + 1;
        int r = rand() % N + 1;
        if (l > r) swap(l, r);
        int c = 0;
        for (int j = l; j <= r; j ++) {
            c |= 1 << a[j];
        }
        c = __builtin_popcount(c);
        printf("%d %d %d\n", l, r, c);
    }
    while (clock() < 1500);
    return 0;
}