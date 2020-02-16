#include <bits/stdc++.h>

using namespace std;

int a[1000 + 5];
int b[500000 + 5];

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 200;
    int M = N * (N - 1) >> 1;
    int A = 50000;
    // A -= (rand() << 15 | rand()) % (A / 10);
    for (int i = 1; i <= N; i ++) {
        a[i] = (rand() << 15 | rand()) % (A + 1);
        if (i > 1 && rand() % 5 == 0) {
            a[i] = a[i - 1];
        }
        a[i] -= a[i] & 1;
        if (a[i] < A * 0.7) {
            i --;
        }
    }
    a[1] = (rand() << 15 | rand()) % (A / 10);
    a[1] -= a[1] & 1;
    sort(a + 1, a + 1 + N);
    for (int i = 1, k = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            b[k ++] = a[i] + a[j];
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