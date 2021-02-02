#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N;
char is_prime[MAX_N];
int pn, prime[MAX_N / 5];

int main() {
    scanf("%d", &N);
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= N; j ++) {
            is_prime[k] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    printf("%d\n", pn + (N == 1));
    return 0;
}