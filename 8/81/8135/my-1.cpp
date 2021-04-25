#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;
const int MAX_M = 100 + 5;
const int MAX_A = 30000 + 5;

int N, M, A, D;
int a[MAX_N], b[MAX_M];
int n, m, aa[MAX_N], bb[MAX_M];
int f[MAX_A];
int ans;

inline int get_gcd(int x, int y) {
    for (int t; y; t = x, x = y, y = t % y);
    return x;
}
bool check(int K) {
    for (int j = 0; j <= A; j ++) {
        f[j] = 0;
    }
    f[0] = 1;
    for (int i = 0; i < m; i ++) {
        int bi = bb[i];
        if (bi == 0) {
            continue;
        }
        for (int j = bi; j <= A; j ++) {
            f[j] += f[j - bi];
        }
        bi *= K + 1;
        for (int j = A; j >= bi; j --) {
            f[j] -= f[j - bi];
        }
        for (int j = 0; j <= A; j ++) {
            f[j] = f[j] > 0;
        }
    }
    for (int i = 0; i < n; i ++) {
        if (!f[aa[i]]) {
            return false;
        }
    }
    return true;
}
int main() {
    scanf("%d%d", &N, &M);
    for (int i = 0; i < N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 0; i < M; i ++) {
        scanf("%d", &b[i]);
    }
    for (int i = 0, c; i < N; i ++) {
        scanf("%d", &c);
        a[i] = c - a[i];
        A = max(A, a[i]);
    }
    D = get_gcd(N, M);
    ans = 1;
    for (int d = 0; d < D && ans <= A; d ++) {
        n = m = 0;
        for (int i = d; i < N; i += D) {
            aa[n ++] = a[i];
        }
        for (int i = d; i < M; i += D) {
            bb[m ++] = b[i];
        }
        if (!check(ans)) {
            int l = ans + 1, r = A + 1;
            while (l < r) {
                int mid = l + r >> 1;
                if (check(mid)) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            ans = l;
        }
    }
    printf("%d\n", ans <= A ? ans : -1);
    return 0;
}