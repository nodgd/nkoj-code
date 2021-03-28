#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb, reof = 0;
inline char read_char() {
    return rp == rt ? ((rt = rb + fread(rb, 1, BUFFER_SIZE, stdin)) == rb ? -1 : (rp = rb, *rp ++)) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != -1 && ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == -1) {
        return reof = -1;
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 500000 + 5;
const int MAX_SEG = 1 << 20 | 5;

int N, M;
long long ans;
struct Section {
    int l, r, v;
    bool operator < (const Section &b) const {
        return l < b.l;
    }
    long long sum() const {
        return v * (r - l + 1ll) - ((l + r) * (r - l + 1ll) >> 1);
    }
};
set<Section> u;

int main() {
    while (N = read_int(), M = read_int(), reof != -1) {
        for (int i = 1; i <= N; i ++) {
            u.insert((Section){i, i, i});
        }
        for (int i = 1; i <= M; i ++) {
            ans = 0;
            int l = read_int(), r = read_int();
            Section s = (Section) {l, l - 1, r};
            set<Section>::iterator it;
            it = --u.upper_bound((Section){l, 0, 0});
            if (it->l < l && it->v < r) {
                s = *it, u.erase(it);
                u.insert((Section){s.l, l - 1, s.v});
                s.l = l, ans -= s.sum();
            }
            for (; it = u.lower_bound((Section){l, 0, 0}), it->l <= r && it->v < r; u.erase(it)) {
                s.r = it->r, ans -= it->sum();
            }
            if (s.l <= s.r) s.v = r, ans += s.sum(), u.insert(s);
            printf("%lld\n", ans);
        }
        u.clear();
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}