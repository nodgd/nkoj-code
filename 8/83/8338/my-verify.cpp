#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef pair<i64,int> p64;

i64 gcd(i64 x, i64 y) {
    i64 t;
    for (; y; t = x % y, x = y, y = t);
    return x;
}
map<i64,set<i64>> edge;
bool dfs_print(i64 x, i64 fa, i64 y) {
    // printf("dfs_print: x=%lld,edge=", x);
    // for (auto z: edge[x]) {
    //     printf("%lld,", z);
    // }
    // printf("\n");
    // fflush(stdout);
    if (x == y) {
        printf("%lld,", x);
        return 1;
    }
    for (auto z: edge[x]) {
        if (z != fa && dfs_print(z, x, y)) {
            printf("%lld,", x);
            return 1;
        }
    }
    return 0;
}
map<i64,p64> fath;
i64 get_fath(i64 x) {
    if (fath[x].first == x) {
        return x;
    } else {
        p64 &f = fath[x];
        i64 y = get_fath(f.first);
        f.second ^= fath[f.first].second;
        return f.first = y;
    }
}
void merge(i64 x, i64 y, int d) {
    if (!fath.count(x)) {
        fath[x] = make_pair(x, 0);
        edge[x] = set<i64>();
    }
    if (!fath.count(y)) {
        fath[y] = make_pair(y, 0);
        edge[y] = set<i64>();
    }
    edge[x].insert(y);
    edge[y].insert(x);
    get_fath(x), get_fath(y);
    p64 &fx = fath[x], &fy = fath[y];
    d ^= fx.second ^ fy.second;
    printf("  x=%lld,y=%lld\n", x, y);
    if (fx.first == fy.first) {
        if (d) {
            printf("ERROR\n");
            dfs_print(x, 0, y);
            exit(0);
        }
    } else {
        fath[fx.first] = make_pair(fy.first, d);
    }
}

int main() {
    for (i64 x = 2; ; x ++) {
        vector<i64> p;
        if (1) {
            i64 xx = x;
            if (~xx & 1) for (p.push_back(1); ~xx & 1; xx /= 2) p.back() *= 2;
            for (i64 i = 3; i * i <= xx; i += 2) {
                if (xx % i == 0) for (p.push_back(1); xx % i == 0; xx /= i) p.back() *= i;
            }
            if (xx > 1) p.push_back(xx);
            for (i64 &k: p) k *= k;
        }
        int n = p.size();
        printf("x=%lld s=", x);
        for (i64 k: p) printf("%lld,", k);
        printf("\n");
        function<void(int,i64,i64)> dfs = [&] (int i, i64 s, i64 t) {
            if (i == n) {
                if (s == t || (s & 1) != (t & 1)) return;
                if (s < t) swap(s, t);
                i64 y = s - t >> 1, z = s + t >> 1;
                if (gcd(x, y) == 1) {
                    merge(x, z, 1);
                    merge(y, z, 1);
                }
            } else {
                dfs(i + 1, s * p[i], t);
                dfs(i + 1, s, t * p[i]);
            }
        };
        if (p[0] & 1) dfs(1, 1, p[0]);
        else dfs(1, 2, p[0] >> 1);
    }
    return 0;
}