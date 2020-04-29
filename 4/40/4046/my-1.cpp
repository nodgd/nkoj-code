#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1 << 11 | 5;

i64 N, ans;
i64 n, b[MAX_N];

i64 lcm(i64 x, i64 y) {
    i64 u = x, v = y;
    while (v) {
        i64 t = u % v;
        u = v;
        v = t;
    }
    v = x / u * y;
    if (v % x || v % y) {
        return 1e18;
    } else {
        return v;
    }
}

void dfs(int i, int flag, i64 x) {
    if (i > n || x > N) {
        if (x > 1 && x <= N) {
            ans += N / x * flag;
        }
        return;
    }
    dfs(i + 1, flag, x);
    dfs(i + 1, -flag, lcm(x, b[i]));
}

i64 solve(i64 N_) {
    N = N_;
    if (N <= 10) {
        return N / 2 + N / 9;
    }
    queue<i64> q;
    q.push(0);
    n = 0;
    while (q.size()) {
        i64 x = q.front();
        q.pop();
        for (int dx = 2; dx <= 9; dx += 7) {
            i64 y = x * 10 + dx;
            if (y <= N) {
                q.push(y);
                bool ok = true;
                for (int i = 1; i <= n; i ++) {
                    if (y % b[i] == 0) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    b[++ n] = y;
                }
            }
        }
    }
    ans = 0;
    dfs(1, -1, 1);
    return ans;
}

int main() {
    i64 L, R, ans;
    scanf("%lld%lld", &L, &R);
    ans = solve(R) - solve(L - 1);
    printf("%lld\n", ans);
    return 0;
}