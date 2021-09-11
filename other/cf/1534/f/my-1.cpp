#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 400000 + 5;

int N, M, ans;
int hd[MAX_N], hu[MAX_N], fl[MAX_N], fr[MAX_N], f[MAX_N];
char s[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = N; i >= 1; i --) {
        scanf("%s", s + 1);
        for (int j = 1; j <= M; j ++) {
            if (s[j] != '#') continue;
            if (!hu[j]) hu[j] = hd[j] = i;
            if (i == hd[j] - 1) hd[j] = i;
        }
    }
    fl[1] = 1;
    for (int i = 2; i <= M; i ++) {
        fl[i] = hu[i] >= hd[i - 1] ? fl[i - 1] : i;
    }
    fr[M] = M;
    for (int i = M - 1; i >= 1; i --) {
        fr[i] = hu[i] >= hd[i + 1] ? fr[i + 1] : i;
    }
    for (int i = 1; i <= M; i ++) {
        f[fl[i]] = max(f[fl[i]], fr[i]);
    }
    for (int i = 2; i <= M; i ++) {
        f[i] = max(f[i], f[i - 1]);
    }
    for (int i = 1, r = 0; i <= M; i ++) {
        if (i > r) ans ++, r = f[i];
    }
    printf("%d\n", ans);
    return 0;
}