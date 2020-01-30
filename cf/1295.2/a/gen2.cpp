#include <bits/stdc++.h>

using namespace std;

int a[100 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data2.in", "w", stdout);
    int T = 100;
    int N = 100000;
    printf("%d\n", T);
    for (int i = 1; i <= T; i ++) {
        printf("%d\n", i + 1);
    }
    return 0;
}