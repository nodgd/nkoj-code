#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    int N = 1000000;
    int A = 1000000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    return 0;
}