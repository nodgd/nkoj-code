#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
const int MAX_M = 1000 + 5;

int N, M, R;
int f[MAX_N];
struct Section {
    int l, r, v;
    bool operator < (const Section &b) const {
        return l < b.l;
    }
} a[MAX_M];

int main() {
    scanf("%d%d%d", &N, &M, &R);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &a[i].l, &a[i].r, &a[i].v);
    }
    sort(a + 1, a + 1 + M);
    for (int i = 0, j = 1; i <= N; i ++) {
        f[i] = max(f[i], f[i - 1]);
        for (; j <= M && a[j].l == i; j ++) {
            f[a[j].r] = max(f[a[j].r], (a[j].l > R ? f[a[j].l - R] : 0) + a[j].v);
        }
    }
    printf("%d\n", f[N]);
    return 0;
}