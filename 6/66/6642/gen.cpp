#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 100000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        printf("%d %d\n", j, i);
    }
    return 0;
}