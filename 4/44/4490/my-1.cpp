#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_A = 10000000 + 5;

int N, M, A, a[MAX_N];
char is_prime[MAX_A];
int pn, prime[MAX_A >> 2], mp[MAX_A];
int f[MAX_A];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        A = max(A, a[i]);
    }
    for (int i = 2; i <= A; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= A; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mp[i] = i;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= A; j ++) {
            is_prime[k] = 0;
            mp[k] = prime[j];
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int t = a[i]; t > 1; ) {
            f[mp[t]] ++;
            for (int p = mp[t]; t % p == 0; t /= p);
        }
    }
    for (int i = 1; i <= A; i ++) {
        f[i] += f[i - 1];
    }
    scanf("%d", &M);
    for (int i = 1, l, r; i <= M; i ++) {
        scanf("%d%d", &l, &r);
        if (l > A) {
            printf("0\n");
        } else {
            r = min(r, A);
            printf("%d\n", f[r] - f[l - 1]);
        }
    }
    return 0;
}