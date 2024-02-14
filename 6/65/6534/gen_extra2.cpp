#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x6534e3);

int main() {
    int N = 1000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = i * 2 - N;
        if (i < N) x += Rand() % 2;
        int y = 0;
        int r = 1000;
        printf("%d %d %d\n", y, x, r);
    }
    return 0;
}