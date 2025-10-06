#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int T, N;
pair<int,int> a[MAX_N];
multiset<int> b, c;
int ans;

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d%d", &a[i].first, &a[i].second);
            c.insert(a[i].second);
        }
        sort(a + 1, a + 1 + N, [&] (const pair<int,int> &s, const pair<int,int> &t) {
            return s.first < t.first || s.first == t.first && s.second > t.second;
        });

        ans = 1.01e9;
        for (int i = 1; i <= N; i ++) {
            // printf("a[%d]=(%d,%d)\n", i, a[i].first, a[i].second);
            c.erase(c.find(a[i].second));
            int t = a[i].first;
            int x = c.size() ? *--c.end() : 0;
            if (c.size()) {
                ans = min(ans, abs(t - x));
            }
            auto it = b.lower_bound(t);
            if (it != b.end()) {
                int y = max(x, *it);
                // printf("t=%d, y=%d\n", t, y);
                ans = min(ans, abs(t - y));
            }
            if (it != b.begin()) {
                int y = max(x, *-- it);
                // printf("t=%d, y=%d\n", t, y);
                ans = min(ans, abs(t - y));
            }
            b.insert(a[i].second);
        }

        printf("%d\n", ans);
        b.clear(), c.clear();
    }
    return 0;
}