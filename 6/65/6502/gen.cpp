#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int fath[MAX_N], son[MAX_N], bro[MAX_N];
long long a[MAX_N], S, sort_s, aa[MAX_N];
int size[MAX_N];
int p[MAX_N];
bool lk[MAX_N];

long long lcm(long long a, long long b) {
    long long c = a, d = b;
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return c / a * d;
}

bool cmp(int i, int j) {
    return aa[i] < aa[j] || aa[i] == aa[j] && i < j;
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 1000000;
    int A = 1000000000;
    long long S = 1;
    for (int i = 2; i <= N; i ++) {
        int j = i - rand() % 5 - 1;
        j = max(j, 1);
        fath[i] = j;
        bro[i] = son[j];
        son[j] = i;
    }
    long long SSSS = 1e12;
    while (true) {
        S = 0;
        for (int i = 1; i <= 8; i ++) {
            S = S << 15 | rand();
        }
        S = abs(S);
        S = S % (SSSS / 10 * 2 + 1);
        S = SSSS / 10 * 4 + S;
        int c = 0;
        for (long long i = 2; i * i <= S && i <= N; i ++) {
            c += S % i == 0;
        }
        if (c > 60) {
            fprintf(stderr, "S = %lld, c = %d\n", S, c);
            break;
        }
    }
    for (int i = N; i >= 2; i --) {
        size[fath[i]] += ++ size[i];
        a[i] = 1.0 * S / N * size[i] + 0.5;
        // fprintf(stderr, "%.2f\n", 1.0 * S / a[i] - 1.0 * N / size[i]);
    }
    ++ size[1];
    assert(size[1] == N);
    a[1] = S;
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    for (int i = 2; i <= 10; i ++) {
        if (S % i == 0) {
            sort_s = S / i;
            fprintf(stderr, "i = %d, sort_s=%lld\n", i, sort_s);
            for (int j = 1; j <= N; j ++) {
                aa[j] = a[j] % sort_s;
                aa[j] = min(aa[j], sort_s - aa[j]);
                // long long t = a[j] - aa[j];
                // for (int v = son[j]; v; v = bro[v]) {
                //     t -= a[v];
                // }
                // if (t < 0) {
                //     aa[j] = sort_s - aa[j];
                // }
                if (aa[j] && lk[j]) {
                    aa[j] = 1e18;
                }
            }
            sort(p + 1, p + 1 + N, cmp);
            if (aa[p[i]] > A / 5) {
                continue;
            }
            for (int j = 1; j <= i; j ++) {
                int k = p[j];
                fprintf(stderr, "k=%d, size=%d, a[k]=%lld, aa[k]=%lld\n", k, size[k], a[k], aa[k]);
                if (a[k] % sort_s == aa[k] && a[k] - aa[k] != 0) {
                    a[k] -= aa[k];
                } else {
                    a[k] += aa[k];
                }
                aa[j] = a[j] % sort_s;
                aa[j] = min(aa[j], sort_s - aa[j]);
                if (a[j] == aa[j]) {
                    aa[j] = sort_s - aa[j];
                }
                fprintf(stderr, "k=%d, size=%d, a[k]=%lld, aa[k]=%lld\n", k, size[k], a[k], aa[k]);
                lk[k] = true;
                for (int j = k; fath[j] != 1; j = fath[j]) {
                    int fj = fath[j];
                    long long t = 0;
                    for (int v = son[fj]; v; v = bro[v]) {
                        t += a[v];
                    }
                    if (a[fj] <= t) {
                        a[fj] = t + 1;
                        lk [fj] = false;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    for (int i = 2; i <= N; i ++) {
        a[fath[i]] -= a[i];
    }
    for (int i = 2; i <= N; i ++) {
        for (int j = i; j && a[j] < 1; j = fath[j]) {
            long long t = 1 - a[j];
            a[j] += t;
            a[fath[j]] -= t;
        }
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        if (a[i] < 1 || a[i] > A) {
            fprintf(stderr, "a[%d]=%lld\n", i, a[i]);
            assert(0);
        }
        printf("%lld%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        printf("%d%c", fath[i], i < N ? ' ' : '\n');
    }
    return 0;
}