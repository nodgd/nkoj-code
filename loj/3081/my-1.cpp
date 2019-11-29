#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 998244353;

int N, K, S;
int f[MAX_N][MAX_N], ans;

int main() {
    scanf("%d%d", &N, &K);
    if (1) {
        int s, i;
        scanf("%d", &s);
        while (s --) {
            scanf("%d", &i);
            S |= 1 << i;
        }
    }
    f[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= i; j ++) {
            int fij = 0;
            for (int k = 0; k <= 3; k ++) {
            }
        }
    }
    ans = 0;
    for (int j = 1, t = k; j <= N; j ++) {
        for 
    }






}