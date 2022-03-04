#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

mt19937 Rand(0x6843);
int N, a[MAX_N];

int main() {
    N = 500;
    for (int i = 1; i <= N; i ++) a[i] = i;
    shuffle(a + 1, a + 1 + N, Rand);

    freopen("2.in", "w", stdout);
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}