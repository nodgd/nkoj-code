#include <bits/stdc++.h>

using namespace std;

mt19937 Rand((random_device())());

int main() {
    int T = 1000;
    int A = 50;
    printf("%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = Rand() % 8 + 2;
        printf("%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int x = Rand() % (A + 1);
            printf("%d%c", x, i < N ? ' ' : '\n');
        }
    }
    return 0;
}