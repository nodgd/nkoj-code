#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, p, m = 1;
    register int x = 1, y = 1;
    scanf("%d%d", &n, &p);
    for (int i = n; i > 1 && m < p; i --) {
        m = m * i;
    }
    if (m < p) {
        for (register int i = m; i > 1; i --) {
            x = 1ll * x * i % p;
        }
    } else {
        x = 0;
    }
    for (register int i = n; i > 1; i -= 2) {
        y = 1ll * y * i % p;
    }
    printf("%d %d\n", x, y);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}