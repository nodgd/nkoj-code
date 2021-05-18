#include <bits/stdc++.h>

using namespace std;

int main() {
    int A, B, k;
    vector<int> ans(9998);
    scanf("%d%d", &A, &B);
    for (int k = 1; k < 1000; k ++) {
        int a = A * k, b = B * k;
        vector<int> c;
        for (int i = 1; i * i <= b; i ++) {
            if (b % i == 0) {
                c.push_back(i);
                if (i * i < b) c.push_back(b / i);
            }
        }
        sort(c.begin(), c.end());
        printf("k=%d, a=%d, b=%d\n", k, a, b);
        for (; c.size() && c.back() > a; c.pop_back());
        int n = (int)c.size();
        printf("c=");
        for (int i = 0; i < n; i ++) {
            printf("%d%c", c[i], i + 1 < n ? ' ' : '\n');
        }
        static unsigned long long f[1 << 20];
        for (int i = 0; i <= a; i ++) f[i] = 0;
        f[0] = 1;
        for (int i = 0; i < n; i ++) {
            for (int j = a, x = c[i]; j >= x; j --) {
                f[j] |= f[j - x] << 1;
            }
        }
        printf("%llx\n", f[a]);
        if (!f[a]) continue;
        vector<int> tmp;
        if (1) {
            int j = a, k = __builtin_ctzll(f[a]);
            for (int i = 0; i < n; i ++) {
                printf("i=%d, j=%d, k=%d, f=%llx\n", i, j, k, f[j]);
                if (j >= c[i] && (f[j - c[i]] & 1 << k - 1)) {
                    j -= c[i], k --;
                    tmp.push_back(c[i]);
                }
            }
            // reverse(tmp.begin(), tmp.end());
        }
        if ((int)tmp.size() > (int) ans.size()) continue;
        printf("tmp=");
        for (int i = 0; i < (int)tmp.size(); i ++) {
            printf("%d%c", tmp[i], i + 1 < (int)tmp.size() ? ' ' : '\n');
        }
        if ([&] () -> bool {
            if (ans.size() > tmp.size()) return 1;
            for (int i = (int)ans.size() - 1; i >= 0; i --) {
                if (ans[i] != tmp[i]) {
                    return ans[i] > tmp[i];
                }
            }
            return 0;
        } ()) ans = tmp;
        for (int i = 0; i < (int)ans.size(); i ++) {
            printf("%d%c", ans[i], i + 1 < (int)ans.size() ? ' ' : '\n');
        }
    }
    for (int i = 0; i < (int)ans.size(); i ++) {
        printf("%d%c", ans[i], i + 1 < (int)ans.size() ? ' ' : '\n');
    }
    return 0;
}