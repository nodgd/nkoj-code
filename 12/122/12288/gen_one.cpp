#include <bits/stdc++.h>

using namespace std;

mt19937 Rand((random_device())());
const int MAX_N = 100000 + 5;

int a[MAX_N], b[MAX_N];

int main() {
    freopen("1.in", "w", stdout);
    int N = 10;
    int Q = 1000;

    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) a[i] = b[i] = i;
    shuffle(a + 1, a + 1 + N, Rand);
    shuffle(b + 1, b + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        // a[i] = i;
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        // b[i] = i < N ? i + 1 : 1;
        printf("%d%c", b[i], i < N ? ' ' : '\n');
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int t = Rand() % 2 + 1;
        printf("%d\n", t);
    }
    return 0;
}