#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200000 + 5;

int N, nx, ny;
char s[MAX_N];
int f[MAX_N];
i64 L, R, NX, NY;
struct Count {
    i64 x[26];
    Count() {
        for (int i = 0; i < 26; i ++) {
            x[i] = 0;
        }
    }
    Count operator + (const Count &b) const {
        Count c;
        for (int i = 0; i < 26; i ++) {
            c.x[i] = x[i] + b.x[i];
        }
        return c;
    }
    Count operator * (i64 b) const {
        Count c;
        for (int i = 0; i < 26; i ++) {
            c.x[i] = x[i] * b;
        }
        return c;
    }
};
map<i64, Count> mp;

Count solve(i64 m, i64 mx, i64 my) {
    Count res;
    if (m == mx + my && mp.count(m)) {
        return mp[m];
    }
    if (mx + my <= N) {
        for (int i = 1; i <= m; i ++) {
            res.x[s[i] - 'a'] ++;
        }
    } else {
        i64 t = mx - my;
        if (m <= mx) {
            res = solve(m, my, t);
        } else {
            res = solve(mx, my, t) + solve(m - mx, t, my - t);
        }
    }
    if (m == mx + my) {
        mp[m] = res;
    }
    return res;
}

int main() {
    scanf("%s%lld%lld", s + 1, &L, &R);
    N = strlen(s + 1);
    f[1] = 0;
    for (int i = 2, j = 0; i <= N; i ++) {
        for (; j && s[i] != s[j + 1]; j = f[j]);
        j += s[i] == s[j + 1];
        f[i] = j;
    }
    for (ny = N; ny << 1 >= N; ny = f[ny]);
    nx = (N >> 1) - ny;
    // printf("nx=%d, ny=%d\n", nx, ny);
    NX = nx, NY = ny;
    for (i64 t; NX + NY < R; t = NX, NX += NY, NY = t);
    Count ans = solve(R, NX, NY) + solve(L - 1, NX, NY) * -1;
    for (int i = 0; i < 26; i ++) {
        printf("%lld%c", ans.x[i], i < 25 ? ' ' : '\n');
    }
    return 0;
}