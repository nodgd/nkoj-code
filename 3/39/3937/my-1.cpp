#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, pos[MAX_N], c[MAX_N], cc[MAX_N], ccc[MAX_N];
long long ans;

void merge_sort(int l, int r) {
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    merge_sort(l, mid);
    merge_sort(mid + 1, r);
    for (int i = l, j = mid + 1, k = l; i <= mid || j <= r;) {
        if (i <= mid && (j > r || cc[i] <= cc[j])) {
            ans += j - mid - 1;
            ccc[k ++] = cc[i ++];
        } else {
            ccc[k ++] = cc[j ++];
        }
    }
    for (int i = l; i <= r; i ++) {
        cc[i] = ccc[i];
    }
}


int main() {
    scanf("%d", &N);
    for (int i = 1, a; i <= N; i ++) {
        scanf("%d", &a);
        pos[a] = i;
    }
    for (int i = 1, b; i <= N; i ++) {
        scanf("%d", &b);
        c[pos[b]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        cc[i] = c[i];
    }
    merge_sort(1, N);
    long long t1 = ans, t2 = ans;
    for (int i = 1; i <= N; i ++) {
        cc[c[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        t1 -= c[i] - 1;
        t1 += N - c[i];
        ans = min(ans, t1);
        t2 -= cc[i] - 1;
        t2 += N - cc[i];
        ans = min(ans, t2);
    }
    printf("%lld\n", ans);
    return 0;
}