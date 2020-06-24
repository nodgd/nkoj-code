#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;

int N, ans, r[MAX_N << 1], l[MAX_N];
char s0[MAX_N], s[MAX_N << 1];

int main() {
    while (scanf("%s", s0 + 1) != -1) {
        N = strlen(s0 + 1);
        for (int i = 1; i <= N; i ++) {
            s[i << 1] = s0[i];
            s[i << 1 | 1] = '_';
            l[i] = i;
        }
        s[0] = '$', s[1] = '_', s[N + 1 << 1] = '#';
        for (int i = 2, o = 2; i <= N << 1; i ++) {
            int k = max(0, min(r[o + o - i], o + r[o] - i));
            for (; s[i + k] == s[i - k]; k ++);
            r[i] = k;
            o = o + r[o] < i + r[i] ? i : o;
            l[i + k - 2 >> 1] = min(l[i + k - 2 >> 1], i - k + 2 >> 1);
        }
        ans = 0;
        int p = l[N], q = l[N];
        for (int i = N; i >= 1; i --) {
            q = min(q, l[i]);
            if (i < p) {
                p = q;
                ans ++;
            }
            // printf("i=%d:%c, l=%d, p=%d, q=%d, ans=%d\n", i, s0[i], l[i], p, q, ans);
        }
        printf("%d\n", ans);
    }
    return 0;
}