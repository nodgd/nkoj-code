#include <bits/stdc++.h>

using namespace std;

mt19937 Rand((random_device())());

int main() {
    int n = 10;
    printf("%d\n", n);
    for (int i = 2; i <= n; i ++) {
        int j = Rand() % (i - 1) + 1;
        printf("%d %d\n", i, j);
    }
    return 0;
}