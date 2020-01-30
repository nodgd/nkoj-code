#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100 + 5;
const int P = 998244353;

int N, A;
i64 al[MAX_N], ar[MAX_N], av[MAX_N];
int inv[MAX_N], fc[MAX_N][MAX_N], fs[MAX_N][MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * a % P;
        }
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &al[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &ar[i]);
        ar[i] ++;
    }
    for (int i = 2; i <= N; i ++) {
        al[i] = max(al[i], al[i - 1]);
    }
    for (int i = N - 1; i >= 1; i --) {
        ar[i] = min(ar[i], ar[i + 1]);
    }
    for (int i = 1; i <= N; i ++) {
        av[i * 2 - 1] = al[i];
        av[i * 2] = ar[i];
    }
    sort(av + 1, av + 1 + N + N);
    A = unique(av + 1, av + 1 + N + N) - av - 1;
    for (int i = 1; i <= N; i ++) {
        al[i] = lower_bound(av + 1, av + 1 + A, al[i]) - av;
        ar[i] = lower_bound(av + 1, av + 1 + A, ar[i]) - av;
    }
    inv[1] = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    for (int j = 0; j < A; j ++) {
        fc[0][j] = 1;
        fs[0][j] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = al[i]; j < ar[i]; j ++) {
            int m = (av[j + 1] - av[j]) % P;
            int cc = 1, cs = 1;
            int sav = (av[j] + av[j + 1] - 1) % P
                    * ((av[j + 1] - av[j]) % P) % P
                    * inv[2] % P;
            for (int ii = i - 1; ii >= 0; ii --) {
                cc = 1ll * cc * (m + i - ii - 1) % P * inv[i - ii] % P;
                fc[i][j] = (fc[i][j] + 1ll * fc[ii][j - 1] * cc) % P;
                fs[i][j] = (fs[i][j] + 
                            1ll * fs[ii][j - 1] * cc + 
                            1ll * fc[ii][j - 1] * cs % P * sav) % P;
                if (ar[ii] <= j || al[ii] > j) {
                    break;
                }
                cs = 1ll * cs * (m + i - ii) % P * inv[i - ii] % P;
            }
        }
        for (int j = 1; j < A; j ++) {
            fc[i][j] = (fc[i][j] + fc[i][j - 1]) % P;
            fs[i][j] = (fs[i][j] + fs[i][j - 1]) % P;
        }
    }
    printf("%d\n", fs[N][A - 1]);
    return 0;
}