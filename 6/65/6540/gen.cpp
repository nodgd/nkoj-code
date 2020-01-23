#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 10000;
    int A = 26;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = rand() % A;
        int b = rand() % A;
        int c = rand() % A;
        printf("%d %d %d\n", a, b, c);
    }
    return 0;
}