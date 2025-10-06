#include <bits/stdc++.h>

using namespace std;

int T, N;
unsigned char ans[52 << 24];

int get_hash(int a[]) {
    int h = N == 6 ? 0 : 51;
    for (int i = N - 1; i >= 1; i --) {
        h = h << 6 | a[i];
    }
    return h;
}

int dfs(int a[]) {
    int a0 = a[0];
    if (a0) for (int i = 0; i < N; i ++) a[i] -= a0;
    int ah = get_hash(a);
    if (!a[N - 1]) return a0;
    if (ans[ah]) return ans[ah] - 1 + a0;
    int res = 1e9, b[6] = {};
    for (int i = 0; i < N; i ++) {
        if (i && a[i] == a[i - 1]) continue;
        for (int j = i + 1; j < N; j ++) {
            if (a[j] == a[j - 1]) continue;
            b[0] = a[0], b[1] = a[1], b[2] = a[2];
            b[3] = a[3], b[4] = a[4], b[5] = a[5];
            int t = a[i] + a[j] >> 1, l = i, r = j;
            for (; l < j && t > b[l + 1]; l ++) b[l] = b[l + 1];
            for (; r > i && t < b[r - 1]; r --) b[r] = b[r - 1];
            b[l] = b[r] = t;
            res = min(res, dfs(b));
        }
    }
    ans[ah] = res + 1;
    return res + a0;
}

int main() {
    for (scanf("%d", &T); T --; ) {
        int a[55];
        scanf("%d", &N);
        for (int i = 0; i < N; i ++) scanf("%d", &a[i]);
        sort(a, a + N);
        N = min(N, 6);
        for (int i = N; i < 6; i ++) a[i] = 0;
        int res = dfs(a);
        printf("%d\n", res);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}