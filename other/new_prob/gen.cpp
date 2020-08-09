#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int a[MAX_N], b[MAX_N];

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    int N = 200000;
    for (int i = 1; i <= N; i ++) {
        a[i] = b[i] = i;
    }
    random_shuffle(a + 1, a + 1 + N);
    random_shuffle(b + 1, b + 1 + N);
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", b[i], i < N ? ' ' : '\n');
    }
    return 0;
}