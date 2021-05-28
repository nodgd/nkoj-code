#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const i64 NONE = 0x7f6f5f4f3f2f2f0f;
const i64 NICE = 0x7f8f9faffbcbdfef;

int K, Q, D, M;
map<int,vector<int>> a;
unordered_map<i64, pair<int,i64>> f;

void dfs(i64 n) {
    if (f.find(n) != f.end()) return;
    f[n] = make_pair(0, NONE);
    vector<int> &an = a[(n % K + K) % K];
    for (int x: an) {
        i64 nn = (n - x) / K;
        if (nn == 0) {
            f[n] = make_pair(x, NICE);
            return;
        } else {
            dfs(nn);
            if (f[nn].second != NONE) {
                f[n] = make_pair(x, nn);
                return;
            }
        }
    }
}
int main() {
    scanf("%d%d%d%d", &K, &Q, &D, &M);
    for (int i = 1, x; i <= D; i ++) {
        scanf("%d", &x);
        a[(x % K + K) % K].push_back(x);
    }
    for (int i = 1; i <= Q; i ++) {
        i64 N;
        scanf("%lld", &N);
        dfs(N);
        if (f[N].second == NONE) {
            printf("IMPOSSIBLE\n");
        } else {
            vector<int> ans;
            for (; N != NICE; N = f[N].second) ans.push_back(f[N].first);
            for (int i = (int)ans.size() - 1; i >= 0; i --) {
                printf("%d%c", ans[i], i > 0 ? ' ' : '\n');
            }
        }
    }
    return 0;
}