#include <bits/stdc++.h>

using namespace std;

mt19937 Rand((random_device())());
int pid;
char fn[1000];

int main() {
    int N = 8;
    int Q = 8;
    int A = 4;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        printf("%d %d\n", i, j);
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int x = Rand() % N + 1;
        int y = Rand() % N + 1;
        printf("%d %d\n", x, y);
    }
    return 0;
}