#include <bits/stdc++.h>

using namespace std;

const int MAX_S = 1000000 + 5;
const int MAX_M = 12000 + 5;

int T, P, G;
int Bs, Bn, gs;
pair<int,int> bs[MAX_S];
int M;
char is_prime[MAX_M];
int pn, prime[MAX_M >> 3];
int logp[MAX_M];
int nw;
pair<int,int> w[MAX_M];
long long ans;

int power_mod(int a, int b, int p) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) {
            c = 1ll * c * a % P;
        }
        a = 1ll * a * a % P;
    }
    return c;
}
void init_root() {
    vector<int> pr;
    int x = P - 1;
    if (~x & 1) {
        pr.push_back(2);
        x /= x & -x;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            pr.push_back(i);
            do {
                x /= i;
            } while (x % i == 0);
        }
    }
    if (x > 1) {
        pr.push_back(x);
    }
    for (G = 2; G < P; G ++) {
        int ok = 1;
        for (int p: pr) {
            if (power_mod(G, (P - 1) / p, P) == 1) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            break;
        }
    }
}
void init_bsgs() {
    Bs = min(MAX_S - MAX_S % 10, P - 1);
    Bn = (P - 2) / Bs + 1;
    bs[0] = make_pair(1, 0);
    for (int i = 1; i < Bs; i ++) {
        bs[i].first = 1ll * bs[i - 1].first * G % P;
        bs[i].second = i;
    }
    sort(bs, bs + Bs);
    gs = power_mod(G, P - 1 - Bs, P);
}
int query_bsgs(int x) {
    if (!x) {
        return -1;
    }
    for (int i = 0, t = 1; i < Bn; i ++, t = 1ll * t * gs % P) {
        int y = 1ll * x * t % P;
        int j = lower_bound(bs, bs + Bs, make_pair(y, 0)) - bs;
        if (bs[j].first == y) {
            return i * Bs + bs[j].second;
        }
    }
    return -1;
}
void init_all() {
    init_root();
    init_bsgs();
    M = min(MAX_M - MAX_M % 10, P - 1);
    for (int i = 2; i <= M; i ++) {
        is_prime[i] = 1;
    }
    logp[1] = 0;
    for (int i = 2; i <= M; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            logp[i] = query_bsgs(i);
        }
        for (int j = 1, t; j <= pn && (t = i * prime[j]) <= M; j ++) {
            is_prime[t] = 0;
            logp[t] = logp[i] + logp[prime[j]];
            logp[t] -= logp[t] >= P - 1 ? P - 1 : 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    int t = P - 1 >> 1;
    for (int i = 1; i <= M; i ++) {
        logp[i] += t;
        logp[i] -= logp[i] >= P - 1 ? P - 1 : 0;
    }
}
int exgcd(int a, int b, int &x, int &y) {
    if (!b) {
        return x = 1, y = 0, a;
    } else {
        int d = exgcd(b, a % b, y, x);
        y -= a / b * x;
        return d;
    }
}

int main() {
    scanf("%d%d", &P, &T);
    init_all();
    for (int tid = 1, x; tid <= T; tid ++) {
        scanf("%d", &x);
        if (x == 1) {
            ans = P;
        } else {
            ans = 0;
            int k, val, mx;
            for (k = 0, val = mx = 1; k <= P - 1 && mx < P - M; k ++) {
                ans += mx;
                val = 1ll * val * x % P;
                mx = max(mx, val);
            }
            if (k <= P - 1) {
                int t = query_bsgs(x), k0 = 0, _ = 0;
                int t0 = exgcd(t, P - 1, k0, _);
                int n = (P - 1) / t0;
                k0 += k0 < 0 ? n : 0;
                nw = 0;
                for (int y = mx + 1; y <= P - 1; y ++) {
                    int s = logp[P - y];
                    if (s % t0 == 0) {
                        int k = 1ll * k0 * (s / t0) % n;
                        w[++ nw] = make_pair(k, y);
                    }
                }
                sort(w + 1, w + nw + 1);
                w[++ nw] = make_pair(P, P);
                for (int i = 1; i <= nw; i ++) {
                    if (mx < w[i].second) {
                        ans += 1ll * mx * (w[i].first - k);
                        mx = w[i].second;
                        k = w[i].first;
                    }
                }
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}