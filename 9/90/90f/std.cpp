#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long mod = 998244353;
    const int LOG_K = 42;
    const int SQRT_K = (int) 1e6 + 16;
    int n;
    long long k;
    cin >> n >> k;
    vector<int> p(n, -1);
    for (int i = 1; i < n; i++) {
        cin >> p[i];
        p[i]--;
    }
    vector<vector<int>> g(n);
    for (int i = 1; i < n; i++) {
        g[p[i]].emplace_back(i);
    }
    vector dp1(n, vector(LOG_K, vector<long long>(LOG_K)));
    function<void(int)> dfs = [&](int v) {
        dp1[v][0][0] = 1;
        for (int to : g[v]) {
            dfs(to);
            vector new_dp1(LOG_K, vector<long long>(LOG_K));
            for (int i = 0; i < LOG_K; i++) {
                for (int j = i; j < LOG_K; j++) {
                    for (int ni = 0; ni < LOG_K; ni++) {
                        for (int nj = ni; j + nj < LOG_K; nj++) {
                            new_dp1[max(i, ni)][j + nj] = (new_dp1[max(i, ni)][j + nj] + dp1[v][i][j] * dp1[to][ni][nj]) % mod;
                        }
                    }
                }
            }
            swap(dp1[v], new_dp1);
        }
        vector new_dp1(LOG_K, vector<long long>(LOG_K));
        for (int i = 0; i < LOG_K; i++) {
            for (int j = i; j < LOG_K; j++) {
                for (int ni = i; j + ni < LOG_K; ni++) {
                    if (v == 0 && ni != i) {
                        break;
                    }
                    new_dp1[ni][j + ni] += dp1[v][i][j];
                    if (new_dp1[ni][j + ni] >= mod) {
                        new_dp1[ni][j + ni] -= mod;
                    }
                }
            }
        }
        swap(dp1[v], new_dp1);
    };
    dfs(0);
    vector<long long> f(LOG_K);
    for (int i = 0; i < LOG_K; i++) {
        for (int j = 0; j < LOG_K; j++) {
            f[j] += dp1[0][i][j];
            if (f[j] >= mod) {
                f[j] -= mod;
            }
        }
    }
    vector<bool> is_prime(SQRT_K, true);
    is_prime[0] = is_prime[1] = false;
    map<long long, long long> dp2;
    dp2[k] = 1;
    for (int x = 2; x <= k / x; x++) {
        if (!is_prime[x]) {
            continue;
        }
        for (int y = x * 2; y < SQRT_K; y += x) {
            is_prime[y] = false;
        }
        vector<long long> pows(1, 1);
        while (pows.back() <= k / x) {
            pows.emplace_back(pows.back() * x);
        }
        for (auto iter = dp2.lower_bound(pows[2]); iter != dp2.end(); iter++) {
            auto [remain, value] = *iter;
            for (int i = 2; i < (int) pows.size(); i++) {
                if (remain < pows[i]) {
                    break;
                }
                dp2[remain / pows[i]] = (dp2[remain / pows[i]] + value * f[i]) % mod;
            }
        }
    }
    long long ans = 0;
    for (auto [remain, value] : dp2) {
        ans = (ans + remain % mod * value) % mod;
    }
    cout << ans << '\n';
    return 0;
}