#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int main() {
    i64 M, K, M_, n = 0, ans1, ans2 = -1;
    scanf("%lld%lld%lld", &M, &K, &M_);
    set<i64> s;
    ans1 = M;
    while (true) {
        s.insert(M);
        i64 t = ceil(sqrt(M)) + 0.5;
        bool ok = false;
        for (i64 dt = 0; dt < K; dt ++) {
            if (((t + dt) * (t + dt) - M) % K == 0) {
                t = t + dt;
                ok = true;
                break;
            }
        }
        if (!ok) {
            ans1 = -1;
            if (M_ >= M && (M_ - M) % K == 0) {
                ans2 = n + (M_ - M) / K;
            }
            break;
        }
        ans1 = ans1 < t * t ? t * t : ans1;
        if (ans2 == -1 && M_ >= M && M_ <= t * t && (M_ - M) % K == 0) {
            ans2 = n + (M_ - M) / K;
        }
        if (s.count(t)) {
            break;
        }
        s.insert(t);
        n += (t * t - M) / K + 1;
        // fprintf(stderr, "M=%lld,t*t=%lld,t=%lld,n=%lld\n", M, t * t, t, n);
        M = t;
    }
    printf("%lld\n", ans1);
    printf("%lld\n", ans2);
    return 0;
}