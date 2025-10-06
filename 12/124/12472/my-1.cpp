#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 22 | 5;

mt19937 Rand(123);
int T, N;
bool isp[MAX_N];
int a[MAX_N], ok;
int l[MAX_N], r[MAX_N], la;

void init() {
    N = 1 << 20;
    for (int i = 2; i <= N; i ++) {
        isp[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (isp[i]) {
            for (int j = i << 1; j <= N; j += i) {
                isp[j] = 0;
            }
        }
    }
}

void dfs(int i) {
    if (i == N) {
        ok = 1;
        return;
    }
    int la_ = la;
    for (int j = la; j >= 0; j = l[j]) {
        if (!i || isp[a[i - 1] ^ j]) {
            a[i] = j;
            r[l[j]] = r[j];
            l[r[j]] = l[j];
            if (la == j) la = l[j];
            dfs(i + 1);
            if (ok) return;
            la = la_;
            l[r[j]] = j;
            r[l[j]] = j;
        }
        if (j == 0) break;
    }
}
void solve() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        l[i] = max(0, i - 1);
        r[i] = i + 1;
    }
    la = N - 1;
    ok = 0;
    dfs(0);
    if (!ok) {
        printf("-1\n");
        return;
    }
    for (int i = 0; i < N; i ++) {
        printf("%d%c", a[i], i + 1 < N ? ' ' : '\n');
        if (i) assert(isp[a[i - 1] ^ a[i]]);
    }
}

int main() {
    init();
    for (scanf("%d", &T); T --; solve());
    return 0;
}