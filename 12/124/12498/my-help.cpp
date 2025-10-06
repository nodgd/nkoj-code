#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const i64 m0 = 63;
const i64 m1 = 1 | 1 << 6 | 1 << 12 | 1 << 18 | 1 << 24 | 1 << 30;

int main() {
    unordered_set<i64> vis;
    queue<i64> q;
    vector<i64> r;
    for (int i = 0; i < 36; i ++) {
        q.push(1ll << i);
    }
    // q.push(1 << 15);
    while (!q.empty()) {
        i64 s = q.front();
        q.pop();
        for (int i = 0; i < 36; i ++) {
            if (s >> i & 1) continue;
            i64 t = 0;
            if (i % 6 != 0) t += s >> i - 1 & 1;
            if (i % 6 != 5) t += s >> i + 1 & 1;
            if (i / 6 != 0) t += s >> i - 6 & 1;
            if (i / 6 != 5) t += s >> i + 6 & 1;
            if (t == 0) continue;
            t = s | 1ll << i;
            if (vis.count(t)) continue;
            vis.insert(t);
            if (__builtin_popcountll(t) == 6) {
                if ((t & m0) > 0 && (t & m1) > 0) {
                    r.push_back(t);
                }
            } else {
                q.push(t);
            }
        }
    }
    
    sort(r.begin(), r.end());
    vector<vector<i64>> R;
    auto check = [&] (i64 a, i64 b) {
        i64 c = 0, t;
        for (int j = 0; j < 4; j ++) {
            if (a == b) return 1;
            for (int x = 0; x < 6; x ++) {
                for (int y = 0; y < 6; y ++) {
                    t = a >> (x * 6 + y) & 1;
                    c |= t << (y * 6 + 5 - x);
                }
            }
            for (; (c & m0) == 0; c >>= 6);
            for (; (c & m1) == 0; c >>= 1);
            a = c, c = 0;
        }
        return 0;
    };
    for (i64 s: r) {
        bool flag = 0;
        for (int i = 0; i < (int)R.size(); i ++) {
            for (i64 t: R[i]) {
                if (check(s, t)) {
                    R[i].push_back(s);
                    flag = 1;
                    break;
                }
            }
        }
        if (!flag) {
            R.push_back(vector<i64>(1, s));
        }
    }
    for (int i = 0; i < (int)R.size(); i ++) {
        printf("{");
        for (i64 t: R[i]) {
            printf("%lld,", t);
            // for (int j = 0; j < 36; j ++) {
            //     printf("%lld", t >> j & 1);
            //     if (j % 6 == 5) printf("\n");
            // }
        }
        printf("},\n");
    }
    fprintf(stderr, "vis.size=%d, clock=%d\n", (int)vis.size(), (int)clock());
    return 0;
}