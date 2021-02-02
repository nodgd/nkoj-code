#include <bits/stdc++.h>

using namespace std;

const int P = 998244353;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
void poly_random(int a[], int n, int na) {
    static set<pair<int,int>> s;
    while (n < na) {
        int m = rand() % 2 + 1, p, q;
        m = min(m, na - n);
        do {
            p = (rand() << 15 | rand()) % (P - 1) + 1;
            q = (rand() << 15 | rand()) % P;
        } while (__gcd(p, q) > 1 || s.count(make_pair(p, q)));
        s.insert(make_pair(p, q));
        for (int i = n; i >= 0; i --) {
            a[i + m] = (a[i + m] + 1ll * p * a[i]) % P;
            a[i] = 1ll * q * a[i] % P;
        }
        n += m;
    }
}

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    freopen("gen.out", "w", stderr);
    int na = 16000;
    int nb = 16000;
    int nc = 233;
    static const int MAX_N = 1 << 20 | 5;
    static int a[MAX_N], b[MAX_N];
    a[0] = (rand() << 15 | rand()) % (P - 1);
    poly_random(a, 0, nc);
    int t = (rand() << 15 | rand()) % (P - 1) + 1;
    for (int i = 0; i <= nc; i ++) b[i] = 1ll * a[i] * t % P;
    t = power_mod(a[nc], P - 2);
    for (int i = 0; i <= nc; i ++) fprintf(stderr, "%lld%c", 1ll * a[i] * t % P, i < nc ? ' ' : '\n');
    poly_random(a, nc, na);
    poly_random(b, nc, nb);
    printf("%d\n", na);
    for (int i = 0; i <= na; i ++) {
        // a[i] = (rand() << 15 | rand()) % (P - 1) + 1;
        printf("%d%c", a[i], i < na ? ' ' : '\n');
    }
    printf("%d\n", nb);
    for (int i = 0; i <= nb; i ++) {
        // b[i] = (rand() << 15 | rand()) % (P - 1) + 1;
        printf("%d%c", b[i], i < nb ? ' ' : '\n');
    }
    return 0;
}