#include <bits/stdc++.h>

using namespace std;

int N, a[100005], b[100005];

int main() {
    srand(23456);
    for (int i = 1; i < 1e9; i += rand());

    N = 100;
    int A = 100;
    for (int i = 1; i <= N; i ++) {
        a[i] = (rand() << 15 | rand()) % A + 1;
        b[i] = (rand() << 15 | rand()) % A + 1;
        if (a[i] > b[i]) swap(a[i], b[i]);
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", b[i], i < N ? ' ' : '\n');
    }
    return 0;
}