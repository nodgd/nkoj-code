#include <bits/stdc++.h>

using namespace std;

int n, ans;
int x[105], f[105];
char mp[105][105];
map<string, int> id;

int main() {
    while (!cin.eof()) {
        string a, b;
        cin >> a >> b;
        for (char &c: a) {
            c -= c <= 'Z' ? 0 : 32;
        }
        for (char &c: b) {
            c -= c <= 'Z' ? 0 : 32;
        }
        int t = 0;
        for (char c: b) {
            if (isdigit(c)) {
                t = t * 10 + (c - '0');
            } else {
                t = -1;
                break;
            }
        }
        if (!id.count(a)) {
            id[a] = id.size() + 1;
        }
        if (t == -1) {
            if (!id.count(b)) {
                id[b] = id.size() + 1;
            }
            mp[id[a]][id[b]] = 1;
        } else {
            x[id[a]] = t;
            // printf("%d %d\n", id[a], t);
        }
    }
    n = id.size();
    for (int i = 1; i <= n; i ++) {
        int k;
        for (k = 1; k <= n; k ++) {
            bool ok = !f[k];
            for (int j = 1; j <= n && ok; j ++) {
                if (!f[j] && mp[j][k]) {
                    ok = false;
                }
            }
            if (ok) {
                break;
            }
        }
        for (int j = 1; j <= n; j ++) {
            if (mp[j][k]) {
                f[k] = max(f[k], f[j]);
            }
        }
        f[k] += x[k];
        // printf("%d %d\n", k, f[k]);
        ans = max(ans, f[k]);
    }
    printf("%d\n", ans);
    return 0;
}