#include <bits/stdc++.h>

using namespace std;

const int P = 998244353;

typedef pair<int,int> p32;

int N, a[105];
vector<p32> ans;

int power_mod(int a, int b) {
    int c = 1;
    a = (a + P) % P;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a > 0 ? a : -a;
}

void check(int p, int q) {
    if (gcd(p, q) != 1) {
        return;
    }
    int x = 1ll * (p + P) * power_mod(q, P - 2) % P;
    int y = 0;
    for (int i = N; i >= 0; i --) {
        y = (1ll * y * x + a[i]) % P;
    }
    if (y == 0) {
        ans.push_back(make_pair(p, q));
    }
}

bool cmp_by_divi(const p32 &a, const p32 &b) {
    return a.first * b.second < b.first * a.second;
}

int main() {
    scanf("%d", &N);
    for (int i = 0; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    if (a[0] == 0) {
        ans.push_back(make_pair(0, 1));
    }
    int A0 = a[0], An = a[N];
    for (int i = 0; i <= N; i ++) {
        if (a[i]) {
            A0 = a[i];
            break;
        }
    }
    A0 = abs(A0);
    An = abs(An);
    for (int p = 1; p * p <= A0; p ++) {
        if (A0 % p == 0) {
            for (int q = 1; q * q <= An; q ++) {
                if (An % q == 0) {
                    check(p, q);
                    check(-p, q);
                    if (q * q < An) {
                        check(p, An / q);
                        check(-p, An / q);
                    }
                    if (p * p < A0) {
                        check(A0 / p, q);
                        check(-A0 / p, q);
                    }
                    if (q * q < An && p * p < A0) {
                        check(A0 / p, An / q);
                        check(-A0 / p, An / q);
                    }
                }
            }
        }
    }
    sort(ans.begin(), ans.end(), cmp_by_divi);
    printf("%d\n", ans.size());
    for (p32 &t : ans) {
        if (t.second == 1) {
            printf("%d\n", t.first);
        } else {
            printf("%d/%d\n", t.first, t.second);
        }
    }
    return 0;
}