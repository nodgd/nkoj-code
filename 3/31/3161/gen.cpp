#include <bits/stdc++.h>

using namespace std;

int a[1000 + 5];
int b[500000 + 5];

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 666;
    int M = N * (N - 1) >> 1;
    int A = 100000000;
    A -= (rand() << 15 | rand()) % (A / 10);
    for (int i = 1; i <= N; i ++) {
        a[i] = (rand() << 15 | rand()) % (A + 1);
        if (i > 1 && rand() % 5 == 0) {
            a[i] = a[i - 1];
        }
    }
    if (N & 1) {
        A -= A & 1;
        a[N + 1 >> 1] = A >> 1;
    }
    for (int i = 1; i < N + 1 - i; i ++) {
        a[N + 1 - i] = A - a[i];
    }
    sort(a + 1, a + 1 + N);
    // for (int i = 1; i <= N; i ++) {
    //     fprintf(stderr, "%d\n", a[i]);
    // }
    for (int i = 1, k = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            b[k ++] = abs(a[j] - a[i]);
        }
    }
    for (int i = 1; i <= M; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(b[i], b[j]);
    }
    printf("%d\n", N);
    for (int i = 1; i <= M; i ++) {
        printf("%d%c", b[i], i < M ? ' ' : '\n');
    }
    return 0;
}