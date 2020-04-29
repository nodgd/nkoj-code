#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000 + 5;

int N, M, ans;
char a[MAX_N], b[MAX_N];
int c[4], bs, as[MAX_N];

inline int get(char c) {
    return c <= 'C' ? c <= 'A' ? 0 : 1 : c <= 'G' ? 2 : 3;
}

int main() {
    scanf("%s%s", a + 1, b + 1);
    N = strlen(a + 1);
    M = strlen(b + 1);
    for (int i = 0; i < 4; i ++) {
        scanf("%d", &c[i]);
    }
    for (int i = N; i >= 1; i --) {
        as[i] = as[i + 1] + c[get(a[i])];
    }
    for (int i = 1; i <= M; i ++) {
        bs += c[get(b[i])];
    }
    for (int l = 1; l <= N; l ++) {
        int r = l;
        for (int j = 1; j <= M && r <= N; j ++) {
            r += a[r] == b[j];
        }
        int t = as[l] - as[r];
        ans = ans < t ? t : ans;
    }
    ans = bs - ans;
    printf("%d\n", ans);
    return 0;
}