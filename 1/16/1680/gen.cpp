#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
int a[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "wb", stdout);
    int n = 5;
    printf("%d\n", n);
    for (int k = 1; k <= 3; k ++) {
        for (int i = 1; i <= n; i ++) {
            int j = (rand() << 15 | rand()) % i + 1;
            a[i] = a[j];
            a[j] = i;
        }
        for (int i = 1; i <= n; i ++) {
            printf("%d%c", a[i], i < n ? ' ' : '\n');
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}