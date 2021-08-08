#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
char is_prime[MAX_N];
vector<int> prime[MAX_N];
long long ans;

int main() {
    scanf("%d", &N);
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[i].push_back(i);
            for (int j = i + i; j <= N; j += i) {
                is_prime[j] = 0;
                prime[j].push_back(i);
            }
        }
    }
    ans = 1;
    for (int i = N; i >= 2; i --) {
        int ok = 1;
        for (int p: prime[i]) {
            ok &= is_prime[p];
        }
        if (ok) {
            ans += i;
            for (int p: prime[i]) {
                is_prime[p] = 0;
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}