#include <bits/stdc++.h>

using namespace std;

int a[233];

int gcd(int x, int y) {
    while (y) {
        int t = x;
        x = y;
        y = t % x;
    }
    return x;
}

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data20.in", "w", stdout);
    int N = 1e9;
    int M = 10;
    int A = 60;
    N -= (rand() << 15 | rand()) % (N / 5);
    A = min(A, N);

    auto check = [&] (int k) {
        int res = 0;
        for (int j = 1; j <= M; j ++) {
            if (j != k) {
                res += a[j] == a[k] ? 1e5 :  gcd(a[j], a[k]) > 1;
            }
        }
        return res;
    };

    for (int i = 1; i <= M; i ++) {
        do {
            a[i] = (rand() << 15 | rand()) % (i == 0 ? N / 10 - 2 : A - 2) + 2;
        } while (check(i) > 1e4);
    }
    for (int i = 1; i <= M * 7; i ++) {
        int l = 0, lc = 0;
        for (int j = 1; j <= M; j ++) {
            int jc = check(j);
            if (lc < jc) {
                l = j, lc = jc;
            }
        }
        do {
            a[l] = (rand() << 15 | rand()) % (A - 2) + 2;
        } while (check(l) > 0);
    }
    random_shuffle(a + 1, a + 1 + M);

    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        printf("%d%c", a[i], i < M ? ' ' : '\n');
    }
    return 0;
}