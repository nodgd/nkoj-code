#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
int a[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);

    int N = 1000000;
    int Q = 20;
    for (int i = 1; i <= N; i ++) a[i] = i;
    random_shuffle(a + 1, a + 1 + N);
    random_shuffle(a + 1, a + 1 + N);
    random_shuffle(a + 1, a + 1 + N);
    random_shuffle(a + 1, a + 1 + N);
    random_shuffle(a + 1, a + 1 + N);


    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    printf("%d\n", Q);
    for (int i = 1, x; i <= Q; i ++) {
        if (i <= Q / 2) x = i - 1;
        else x = 1 << i - 1;
        x = min(x, 1000000);
        printf("%d\n", x);
    }
    return 0;
}