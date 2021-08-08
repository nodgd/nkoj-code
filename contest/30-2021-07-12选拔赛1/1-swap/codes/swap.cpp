#include <bits/stdc++.h>

const int MAX_N = 1000000 + 5;

int N, a[MAX_N], p[MAX_N], b[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N << 1; i ++) {
        scanf("%d", &a[i]);
        p[a[i] + N] = i;
    }
    for (int i = 1; i <= N << 1; i ++) {
        if (b[i]) continue;
        b[i] = a[i];
        for (int j = i, k; ; j = k) {
            k = p[-b[j] + N];
            j = j & 1 ? j + 1 : j - 1;
            b[j] = a[k], b[k] = a[j];
            if (j == k) break;
        }
    }
    printf("Yes\n");
    for (int i = 1; i <= N << 1; i ++) {
        printf("%d%c", b[i], i < N << 1 ? ' ' : '\n');
    }
    return 0;
}