#include <bits/stdc++.h>

using namespace std;

int a[1000005];

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    int N = 100000;
    int A = 1000000000;
    for (int i = 1, x, dx = 1; i <= N; i ++) {
        if (i > 1 && (rand() << 15 | rand()) % 234567) {
            if (x == 1) dx = 1;
            else if (x == A) dx = -1;
            else if (rand() % 233 == 0) dx = -dx;
            x += dx;
        } else if (i > 1 && (rand() & 1)) {
            x = (rand() << 15 | rand()) % (i - 1) + 1;
            x = a[x];
        } else {
            x = (rand() << 15 | rand()) % A + 1;
        }
        a[i] = x;
    }
    if (N == 100000) {
        for (int i = 1; i <= 100; i ++) {
            int l = (rand() << 15 | rand()) % N + 1;
            int r = l + 10 + rand() % 40;
            r = r > N ? N : r;
            random_shuffle(a + l, a + r + 1);
        }
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}