#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N, M, C;
long long ans;
struct Item {
    int mx, smx, cnt;
};
vector<Item> a, b;

void read_and_init(int n, vector<Item> &f) {
    static int v[MAX_N];
    map<pair<int,int>, int> g;
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &v[i]);
        int mx = -1, smx = -1;
        for (int j = i; j >= 1; j --) {
            if (mx < v[j]) {
                smx = mx, mx = v[j];
            } else if (smx < v[j]) {
                smx = v[j];
            }
            g[make_pair(mx, smx)] += 1;
        }
    }
    for (auto t: g) {
        f.push_back((Item){t.first.first, t.first.second, t.second});
    }
}

int main() {
    scanf("%d%d%d", &N, &M, &C);
    read_and_init(N, a);
    read_and_init(M, b);
    for (auto u: a) {
        for (auto v: b) {
            int x = u.mx > v.mx ? max(u.smx, v.mx) : max(u.mx, v.smx);
            if (x == C) ans += 1ll * u.cnt * v.cnt;
        }
    }
    printf("%lld\n", ans);
    return 0;
}