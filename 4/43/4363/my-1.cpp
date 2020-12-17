#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef pair<i64,int> p96;

const int M = 4000000;
const int MAX_M = M + 5;

char is_prime[MAX_M];
int pn, prime[MAX_M];
i64 sphi[MAX_M];
int smu[MAX_M];
unordered_map<int,p96> s;

void init_prime() {
    for (int i = 2; i <= M; i ++) {
        is_prime[i] = 1;
    }
    sphi[1] = smu[1] = 1;
    for (int i = 2; i <= M; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            sphi[i] = i - 1;
            smu[i] = -1;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= M; j ++) {
            is_prime[k] = 0;
            if (i % prime[j]) {
                sphi[k] = sphi[i] * (prime[j] - 1);
                smu[k] = -smu[i];
            } else {
                sphi[k] = sphi[i] * prime[j];
                break;
            }
        }
    }
    for (int i = 2; i <= M; i ++) {
        sphi[i] += sphi[i - 1];
        smu[i] += smu[i - 1];
    }
}
p96 solve(int n) {
    if (n <= M) {
        return make_pair(sphi[n], smu[n]);
    } else if (s.count(n)) {
        return s[n];
    }
    p96 res(n * (n + 1ll) >> 1, 1), a(0, 0), b;
    for (int l = 1, t, r; (r = n / (t = n / l)) < n; l = r + 1) {
        b = solve(r);
        res.first -= (b.first - a.first) * (t - 1);
        res.second -= (b.second - a.second) * (t - 1);
        a = b;
    }
    s[n] = res;
    return res;
}

int main() {
    init_prime();
    int T, N;
    scanf("%d", &T);
    while (T --) {
        scanf("%d", &N);
        p96 res = solve(N);
        printf("%lld %d\n", res.first, res.second);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}