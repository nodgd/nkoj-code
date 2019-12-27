#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M, a[MAX_N], c[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int k = 1; k <= M; k ++) {
        int l, r, ans0, ans1;
        scanf("%d%d", &l, &r);
        for (int i = l; i <= r; i ++) {
            c[a[i]] = k;
        }
        for (ans0 = 1; c[ans0] == k; ans0 ++);
        for (ans1 = ans0 + 1; c[ans1] == k; ans1 ++);
        printf("%d %d\n", ans0, ans1);
    }
    return 0;
}