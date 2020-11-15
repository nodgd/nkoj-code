#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int T, N;
char is_prime[MAX_N], is_p2p[MAX_N];
int pn, prime[MAX_N];
int mpr[MAX_N];
int n, x[MAX_N], y[MAX_N];
vector<pair<int,int> > ans;

int main() {
    N = 200000;
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mpr[i] = i;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= N; j ++) {
            is_prime[k] = 0;
            mpr[k] = prime[j];
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    for (int j = 1, k; j <= pn && (k = prime[j] * prime[j + 1]) <= N; j ++) {
        is_p2p[k] = 1;
    }
    scanf("%d", &T);
    while (T --) {
        scanf("%d", &N);
        for (int i = N; i >= 2; i --) {
            if (!is_p2p) 
            if (!x[mpr[i]]) {
                x[mpr[i]] = i;
            } else if (i != mpr[i] * 2){
                ans.push_back();
            } else {
                y[++ n] = i;
            }
        }
        M = n = 0;
        for (int i = 1; i <= N; i ++) m[i] = x[i] = 0;
    }
    return 0;
}