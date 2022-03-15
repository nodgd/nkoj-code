#include <bits/stdc++.h>

using namespace std;

const int MAX_S = 3000000 + 5;
const int P = 998244353;

int N, M, S;
char is_prime[MAX_S];
int pn, prime[MAX_S >> 3], mu[MAX_S];

struct Tuple {
    int x, y, z;
    Tuple() : x(0), y(0), z(0) {}
    Tuple(int x_, int y_, int z_) : x(x_), y(y_), z(z_) {}
} s[MAX_S];
Tuple operator + (const Tuple &a, const Tuple &b) {
    Tuple c;
    c.x = a.x + b.x, c.x -= c.x >= P ? P : 0;
    c.y = a.y + b.y, c.y -= c.y >= P ? P : 0;
    c.z = a.z + b.z, c.z -= c.z >= P ? P : 0;
    return c;
}
Tuple operator - (const Tuple &a, const Tuple &b) {
    Tuple c;
    c.x = a.x - b.x, c.x += c.x < 0 ? P : 0;
    c.y = a.y - b.y, c.y += c.y < 0 ? P : 0;
    c.z = a.z - b.z, c.z += c.z < 0 ? P : 0;
    return c;
}
Tuple operator * (const Tuple &a, int b) {
    Tuple c;
    c.x = 1ll * a.x * b % P;
    c.y = 1ll * a.y * b % P;
    c.z = 1ll * a.z * b % P;
    return c;
}

void init() {
    S = min(N, 3000000);
    for (int i = 2; i <= S; i ++) {
        is_prime[i] = 1;
    }
    mu[1] = 1;
    for (int i = 2; i <= S; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= pn && i * prime[j] <= S; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j]) {
                mu[i * prime[j]] = -mu[i];
            } else {
                break;
            }
        }
    }
    for (int i = 1; i <= S; i ++) {
        s[i] = s[i - 1];
        if (mu[i] == 1) {
            s[i] = s[i] + Tuple(1, i, 1ll * i * i % P);
        } else if (mu[i] == -1) {
            s[i] = s[i] - Tuple(1, i, 1ll * i * i % P);
        }
    }
}

unordered_map<int, Tuple> ss;
Tuple get_s(int n) {
    if (n <= S) return s[n];
    if (ss.count(n)) return ss[n];
    Tuple sn(1, 1, 1);
    int x = 0, y = 0, z = 0;
    for (int i = 1, ii, t; i << 1 <= n; i = ii + 1) {
        t = n / i, ii = n / t;
        Tuple st = get_s(ii) - get_s(i - 1);
        st.x = 1ll * st.x * (t - 1ll) % P;
        st.y = st.y * ((__int128_t)t * (t + 1) / 2 - 1) % P;
        st.z = st.z * ((__int128_t)t * (t + 1) * (t << 1 | 1) / 6 - 1) % P;
        sn = sn - st;
    }
    ss[n] = sn;
    return sn;
}

int main() {
    scanf("%d%d", &N, &M);
    if (N > M) swap(N, M);
    init();
    int ans = 0;
    for (int i = 1, ii; i <= N; i = ii + 1) {
        int tn = N / i, tm = M / i;
        ii = min(N / tn, M / tm);
        tn -= tn >= P ? P : 0, tm -= tm >= P ? P : 0;
        int an = (P - 1ll - tn) * tn % P, am = 2ll * N * tn % P;
        int bn = (P - 1ll - tm) * tm % P, bm = 2ll * M * tm % P;
        int x = 1ll * am * bm % P, z = 1ll * an * bn % P;
        int y = (1ll * an * bm + 1ll * am * bn) % P;
        Tuple s = get_s(ii) - get_s(i - 1);
        ans = (ans + 1ll * s.x * x + 1ll * s.y * y + 1ll * s.z * z) % P;
    }
    printf("%d\n", ans);
    return 0;
}