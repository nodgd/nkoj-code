#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 200000 + 5;
const int P = 998244353;

int N, nl, nr;
i64 a[MAX_N][2];
i64 d[2][MAX_N][2];
pair<i64,i64> vl[MAX_N << 1], vr[MAX_N << 1];
i64 ans;

void solve(int l, int r) {
    if (l == r) {
        ans += a[l][0] + a[l][1];
        return;
    }
    int mid = l + r >> 1;
    for (int k = 0; k < 2; k ++) {
        d[k][mid][k] = a[mid][k];
        d[k][mid][k ^ 1] = a[mid][k] + a[mid][k ^ 1];
        d[k][mid + 1][k] = a[mid + 1][k];
        d[k][mid + 1][k ^ 1] = a[mid + 1][k] + a[mid + 1][k ^ 1];
        for (int i = mid - 1; i >= l; i --) {
            d[k][i][0] = min(d[k][i + 1][0], d[k][i + 1][1] + a[i][1]) + a[i][0];
            d[k][i][1] = min(d[k][i + 1][0] + a[i][0], d[k][i + 1][1]) + a[i][1];
        }
        for (int i = mid + 2; i <= r; i ++) {
            d[k][i][0] = min(d[k][i - 1][0], d[k][i - 1][1] + a[i][1]) + a[i][0];
            d[k][i][1] = min(d[k][i - 1][0] + a[i][0], d[k][i - 1][1]) + a[i][1];
        }
    }
    nl = nr = 0;
    for (int i = l; i <= mid; i ++) {
        vl[++ nl] = make_pair(d[0][i][0] - d[1][i][0], d[1][i][0]);
        vl[++ nl] = make_pair(d[0][i][1] - d[1][i][1], d[1][i][1]);
    }
    for (int i = mid + 1; i <= r; i ++) {
        vr[++ nr] = make_pair(d[0][i][0] - d[1][i][0], d[1][i][0]);
        vr[++ nr] = make_pair(d[0][i][1] - d[1][i][1], d[1][i][1]);
    }
    sort(vl + 1, vl + 1 + nl);
    sort(vr + 1, vr + 1 + nr);
    for (int i = 1, j = nr; i <= nl; i ++) {
        for (; j >= 1 && vl[i].first + vr[j].first >= 0; j --);
        ans = (ans + vl[i].second % P * nr + vl[i].first % P * j) % P;
    }
    for (int i = 1, j = nl; i <= nr; i ++) {
        for (; j >= 1 && vr[i].first + vl[j].first >= 0; j --);
        ans = (ans + vr[i].second % P * nl + vr[i].first % P * j) % P;
    }
    ans %= P;
    solve(l, mid);
    solve(mid + 1, r);
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i][0]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i][1]);
    }
    solve(1, N);
    ans *= 2;
    for (int i = 1; i <= N; i ++) {
        ans += a[i][0] + a[i][1];
    }
    ans = (ans % P + P) % P;
    printf("%lld\n", ans);
    return 0;
}