#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

char n[20];
int L, a[10], b[10];
i64 fac[20], ans;

void calcul() {
    int s = 0;
    for (int i = 0; i < 10; i ++) {
        s += b[i];
    }
    if (s == 0) {
        return;
    }
    i64 res = fac[s];
    for (int i = 0; i < 10; i ++) {
        res /= fac[b[i]];
    }
    ans += res;
    if (!b[0]) {
        return;
    }
    b[0] --;
    res = fac[s - 1];
    for (int i = 0; i < 10; i ++) {
        res /= fac[b[i]];
    }
    ans -= res;
    b[0] ++;
}

void dfs(int i) {
    if (i == 10) {
        calcul();
        return;
    }
    for (b[i] = a[i] ? 1 : 0; b[i] <= a[i]; b[i] ++) {
        dfs(i + 1);
    }
}

int main() {
    scanf("%s", n);
    L = strlen(n);
    for (int i = 0; i < L; i ++) {
        a[n[i] - '0'] ++;
    }
    for (int i = fac[0] = 1; i <= L; i ++) {
        fac[i] = fac[i - 1] * i;
    }
    dfs(0);
    printf("%lld\n", ans);
    return 0;
}