#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000000 + 5;

int N, K;
char a[MAX_N];
int b[128], b_;
int n, c[MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    scanf("%s", a);
    for (int i = 0, x = 0; a[i]; i ++) {
        b[a[i]] = b[a[i]] ? b[a[i]] : ++ b_;
        x = x << 3 | b[a[i]] - 1;
        if (i >= N) {
            x -= b[a[i - N]] - 1 << N * 3;
        }
        if (i + 1 >= N) {
            c[++ n] = x;
        }
    }
    sort(c + 1, c + 1 + n);
    n = unique(c + 1, c + 1 + n) - c - 1;
    printf("%d\n", n);
    return 0;
}