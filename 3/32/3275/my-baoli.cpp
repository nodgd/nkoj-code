#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 40000 + 5;

int N, M, ans;
int A, a[MAX_N], c[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        c[i] = a[i];
    }
    sort(c + 1, c + 1 + N);
    A = unique(c + 1, c + 1 + N) - c - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(c + 1, c + 1 + A, a[i]) - c;
    }
    for (int i = 1; i <= N; i ++) c[i] = 0;
    for (int op, l, r; M --; ) {
        scanf("%d%d%d", &op, &l, &r);
        l = (l + ans) % N + 1;
        r = (r + ans) % N + 1;
        if (l > r) swap(l, r);
        if (op == 1) {
            swap(a[l], a[r]);
        } else {
            ans = 0;
            for (int i = l; i <= r; i ++) {
                for (int j = a[i] + 1; j <= A; j += j & -j) ans += c[j];
                for (int j = a[i]; j >= 1; j -= j & -j) c[j] ++;
            }
            for (int i = l; i <= r; i ++) {
                for (int j = a[i]; j >= 1; j -= j & -j) c[j] = 0;
            }
            printf("%d\n", ans);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}