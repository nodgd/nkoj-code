#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N;
struct City {
    int a, b, la, lc;
    bool operator < (const City &t) const {
        return a < t.a;
    }
} p[MAX_N];
int n, id[MAX_N];
long long ans;

set<pair<int,int>> s;

bool cmp_by_b(const City &a, const City &b) {
    return a.b < b.b;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &p[i].a, &p[i].lc);
        p[i].b = p[i].a + p[i].lc;
        p[i].la = p[i].a;
    }
    sort(p + 1, p + 1 + N, cmp_by_b);
    for (int i = 1; i <= N; i ++) {
        s.insert(make_pair(p[i].a, i));
    }
    for (int i = 1; i <= N; i ++) {
        auto it = -- s.upper_bound(make_pair(p[i].b, MAX_N));
        if (it != s.end() && it->second == i) {
            it --;
        }
        if (it != s.end() && it->second != i) {
            int j = it->second;
            s.erase(make_pair(p[i].a, i));
            s.erase(make_pair(p[j].a, j));
            ans += p[i].lc;
            printf("i=%d pi=(%d,%d,%d,%d), pj=(%d,%d,%d,%d), ans=%d\n",
                i, p[i].a, p[i].b, p[i].la, p[i].lc, p[j].a, p[j].b, p[j].la, p[j].lc, ans
            );
            p[j].a = p[i].a;
            s.insert(make_pair(p[j].a, j));
        }
    }
    for (auto t: s) {
        id[++ n] = t.second;
    }
    for (int i = 1; i <= n; i ++) {
        int j = i < n ? i + 1 : 1;
        ans += max(p[id[i]].lc, p[id[j]].a - p[id[i]].la);
    }
    printf("%lld\n", ans);
    return 0;
}