#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1 << 11 | 5;

i64 N, n, b[MAX_N];
set<i64> U, V;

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
            (flag == 1 ? U : V).insert(x);
        }
        return;
    }
    dfs(i + 1, flag, x);
    dfs(i + 1, -flag, lcm(x, b[i]));
}

void solve(i64 N_) {
    N = N_;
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
    dfs(1, -1, 1);
}

int main() {
    solve(9999999999ll);
    printf("i64 nu=%d, nv=%d;\n", U.size(), V.size());
    printf("const i64 u[]={");
    i64 x0 = 0;
    for (i64 x: U) {
        printf("%lld,", x - x0);
        x0 = x;
    }
    printf("};\n");
    printf("const i64 v[]={");
    x0 = 0;
    for (i64 x: V) {
        printf("%lld,", x - x0);
        x0 = x;
    }
    printf("};\n");
    return 0;
}