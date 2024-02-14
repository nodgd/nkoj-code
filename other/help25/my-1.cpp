// 埃氏筛还真的比线性筛要快

#include <bits/stdc++.h>

using namespace std;

const int MAX_B = 1e6 + 5;

int main() {
    long long N = 1e11;
    long long T = 1e6;
    long long ans = 0;
    
    static bitset<MAX_B> f;
    vector<int> pr;
    f.set(), f[0] = 0, f[1] = 0;
    for (int i = 2; i <= T; i ++) {
        if (f[i]) {
            pr.push_back(i);
            for (int j = i + i; j <= T; j += i) {
                f[j] = 0;
            }
        }
    }
    ans = pr.size();
    for (long long l = T + 1; l <= N; l += T) {
        long long r = min(l + T - 1, N);
        f.set();
        for (int p: pr) {
            long long i = (l - 1) / p + 1;
            if (1ll * p * p > r) break;
            for (i = i * p; i <= r; i += p) {
                f[i - l] = 0;
            }
        }
        for (long long i = l; i <= r; i ++) {
            ans += f[i - l];
        }
    }
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}