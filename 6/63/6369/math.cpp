#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 998244353;

int N, Q, A, a[MAX_N];
int qk[MAX_N], qp[MAX_N], qnext[MAX_N], qlast[MAX_N], qans[MAX_N];
bool is_prime[MAX_N];
int PC, prime[MAX_N], minp[MAX_N];
int inv[MAX_N], bq[MAX_N], bc[MAX_N];

void init_prime() {
    for (int i = 2; i <= A; i ++) {
        is_prime[i] = true;
    }
    for (int i = 2; i <= A; i ++) {
        if (is_prime[i]) {
            prime[++ PC] = i;
            minp[i] = i;
        }
        for (int j = 1, t; j <= PC && (t = i * prime[j]) <= A; j ++) {
            is_prime[t] = false;
            minp[t] = prime[j];
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
}

void init_inv() {
    inv[1] = 1;
    for (int i = 2; i <= A; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    for (int i = 1; i <= A; i ++) {
        bq[i] = 1;
    }
    for (int i = 1; i <= A; i ++) {
        bc[i] = 1;
    }
}

inline int get_inv(int a) {
    if (a <= A) {
        return inv[a];
    } else {
        int b = P - 2, c = 1;
        while (b) {
            if (b & 1) {
                c = 1ll * c * a % P;
            }
            a = 1ll * a * a % P;
            b >>= 1;
        }
        return c;
    }
}

int main() {
    freopen("math.in", "r", stdin);
    freopen("math.out", "w", stdout);
    scanf("%d%d", &N, &Q);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        A = A < a[i] ? a[i] : A;
    }
    for (int i = 1, k, p; i <= Q; i ++) {
        scanf("%d%d", &k, &p);
        p = p > A ? A : p;
        qk[i] = k;
        qp[i] = p;
        qnext[i] = qlast[k];
        qlast[k] = i;
    }
    init_prime();
    init_inv();
    for (int i = 1; i <= N; i ++) {
        for (int t = a[i]; t > 1;) {
            int p = minp[t], q = 0;
            do {
                t /= p;
                q ++;
            } while (t % p == 0);
            int tmp = 1ll * get_inv(bq[p]) * (bq[p] + q) % P;
            bq[p] += q;
            for (int j = p; j <= A; j += j & -j) {
                bc[j] = 1ll * bc[j] * tmp % P;
            }
        }
        for (int k = qlast[i]; k; k = qnext[k]) {
            int p = qp[k], res = 1;
            for (int j = p; j >= 1; j -= j & -j) {
                res = 1ll * res * bc[j] % P;
            }
            qans[k] = res;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}