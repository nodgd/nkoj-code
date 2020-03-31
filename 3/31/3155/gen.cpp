#include <bits/stdc++.h>

using namespace std;

int a[300000 + 5];

int main() {
    srand(time(0));
    freopen("data/TestData002.in", "w", stdout);
    int N = 300000;
    int A = 1000000000;
    for (int i = 1; i <= N; i ++) {
        a[i] = (rand() << 15 | rand()) % A + 1;
    }
    int n1 = N / 3 * 2 + rand() - rand() + rand() - rand();
    sort(a + 1, a + 1 + n1, greater<int>());
    sort(a + 1 + n1, a + 1 + N, greater<int>());
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}