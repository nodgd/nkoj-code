#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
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

typedef long long i64;
typedef pair<int,int> p32;
typedef tuple<i64,i64,i64> t64;
const int MAX_N = 100000 + 5;
const int P = 998244353;

int N;
char is_prime[MAX_N];
int pn, prime[MAX_N >> 2];
int mp[MAX_N], phi[MAX_N];

vector<p32> c[4], pr[MAX_N];
vector<t64> f[2];
i64 ans;

inline int gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}
void init_prime() {
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    phi[1] = 1;
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mp[i] = i;
            phi[i] = i - 1;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= N; j ++) {
            is_prime[k] = 0;
            mp[k] = prime[j];
            if (i % prime[j]) {
                phi[k] = phi[i] * prime[j];
            } else {
                phi[k] = phi[i] * (prime[j] - 1);
                break;
            }
        }
    }
}
vector<p32> merge(vector<p32> &a, vector<p32> &b)  {
    int an = a.size(), bn = b.size();
    vector<p32> c;
    for (int i = 0, j = 0; i < an || j < bn; ) {
        if (i < an && (j >= bn || a[i].first < b[j].first)) {
            c.push_back(a[i]), i ++;
        } else if (j < bn && (i >= an || b[j].first < a[i].first)) {
            c.push_back(b[j]), j ++;
        } else {
            c.push_back(make_pair(a[i].first, max(a[i].second, b[j].second)));
            i ++, j ++;
        }
    }
    return c;
}
void dfs_divisor(int i, i64 v, i64 phi_v, vector<p32> &p, i64 cnt, int k) {
    if (i == (int)p.size()) {
        f[k].push_back(make_tuple(v, phi_v, cnt));
    } else {
        for (int j = 0; j <= p[i].second; j ++) {
            dfs_divisor(i + 1, v, phi_v, p, cnt, k);
            v *= p[i].first;
            phi_v *= p[i].first - !j;
        }
    }
}
void unique(vector<t64> &a) {
    sort(a.begin(), a.end());
    vector<t64> b;
    for (int i = 0, n = a.size(); i < n; i ++) {
        if (b.empty() || get<0>(a[i]) != get<0>(b.back())) {
            b.push_back(make_tuple(get<0>(a[i]), get<1>(a[i]), 0ll));
        }
        get<2>(b.back()) += get<2>(a[i]);
    }
    a.swap(b);
}
void merge_answer(vector<t64> &f0, vector<t64> &f1) {
    unique(f0), unique(f1);
    int n0 = f0.size(), n1 = f1.size();
    for (int i = 0, j = 0; i < n0 || j < n1; ) {
        if (i < n0 && (j >= n1 || get<0>(f0[i]) < get<0>(f1[j]))) {
            i ++;
        } else if (j < n1 && (i >= n0 || get<0>(f0[i]) > get<0>(f1[j]))) {
            j ++;
        } else {
            ans = (ans + (get<1>(f0[i]) % P) * (get<2>(f0[i]) % P) % P * (get<2>(f1[j]))) % P;
            i ++, j ++;
        }
    }
}

int main() {
    N = read_int();
    init_prime();
    for (int k = 0; k < 4; k ++) {
        static int cnt[MAX_N], p[MAX_N];
        for (int i = 1; i <= N; i ++) {
            p[i] = read_int();
        }
        for (int i = 1; i <= N; i ++) {
            if (!p[i]) continue;
            int j = i, jj, t = 0;
            do t ++, jj = p[j], p[j] = 0, j = jj;
            while (j != i);
            cnt[t] ++;
        }
        for (int i = 1; i <= N; i ++) {
            if (!cnt[i]) continue;
            c[k].push_back(make_pair(i, cnt[i]));
            cnt[i] = 0;
            if (pr[i].empty()) {
                vector<p32> &p = pr[i];
                for (int v = i, p_; v > 1; v /= p_) {
                    p_ = mp[v];
                    if (p.empty() || p.back().first != p_) {
                        p.push_back(make_pair(p_, 0));
                    }
                    p.back().second ++;
                }
            }
        }
    }
    for (int k = 0; k < 2; k ++) {
        for (p32 &x: c[k << 1]) {
            for (p32 &y: c[k << 1 | 1]) {
                i64 cnt = 1ll * x.second * y.second * gcd(x.first, y.first);
                vector<p32> p = merge(pr[x.first], pr[y.first]);
                dfs_divisor(0, 1, 1, p, cnt % P, k);
            }
        }
    }
    merge_answer(f[0], f[1]);
    ans = (1ll * N * N * N % P * N % P + ans) % P;
    printf("%lld\n", ans);
    return 0;
}