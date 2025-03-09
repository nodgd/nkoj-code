#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int N, a[MAX_N], b[MAX_N], p[MAX_N], g[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        p[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &b[i]);
    }
    sort(p + 1, p + 1 + N, [&] (int i, int j) {
        return a[i] > a[j];
    });
    long long da = 0, db = 0;
    for (int i = 1; i <= N; i ++) {
        int j = p[i];
        if (da >= 0) {
            da -= a[j];
            db -= b[j];
            g[j] = 1;
        } else {
            da += a[j];
            db += b[j];
            g[j] = 0;
        }
    }
    int f = db > 0;
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", g[i] ^ f, i < N ? ' ' : '\n');
    }
    return 0;
}