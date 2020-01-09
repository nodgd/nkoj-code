#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int N = 100000;
    int A = 2;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % A;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % A;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    return 0;
}