#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q;
int a[MAX_N], b[MAX_N];

int main() {
    scanf("%d%d", &N, &Q);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i], &b[i]);
    }
    for (int l, r, c, d; Q --; ) {
        scanf("%d%d%d%d", &l, &r, &c, &d);
        int ans = 0;
        for (int i = l; i <= r; i ++) {
            ans += (a[i] ^ c) <= min(b[i], d);
        }
        printf("%d\n", ans);
    }
    return 0;
}