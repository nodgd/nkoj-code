#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int N, M, m;
char s[MAX_N], w[MAX_N];
int ans1, ans2;

int main() {
    scanf("%d%d", &N, &M);
    m = M / 4;
    for (int i = 1; i <= N; i ++) {
        scanf("%s", s + 1);
        for (int j = 1; j <= M; j ++) w[j] = s[j];
        int res1 = 0, res2 = 0, k = 0;
        for (int j = 1; j <= M; j ++) {
            if (j < M && w[j] == '1' && w[j + 1] == '1') {
                w[j] = w[j + 1] = '2';
                res1 ++, k ++, j ++;
            }
            if (k == m) break;
        }
        for (int j = 1; j <= M; j ++) {
            if (j < M && (w[j] <= '1' || w[j + 1] <= '1') && k < m) {
                res1 += w[j] == '1' || w[j + 1] == '1';
                k ++, j ++;
            } else {
                res1 += w[j] == '1';
            }
        }
        k = 0;
        for (int j = 1; j < M; j ++) {
            if (s[j] == '0' || s[j + 1] == '0') {
                res2 += s[j] == '1' || s[j + 1] == '1';
                s[j] = s[j + 1] = '2';
                k ++, j ++;
            }
            if (k == m) break;
        }
        for (int j = 1; j <= M; j ++) {
            if (j < M && s[j] <= '1' && s[j + 1] <= '1' && k < m) {
                res2 += s[j] == '1' || s[j + 1] == '1';
                k ++, j ++;
            } else {
                res2 += s[j] == '1';
            }
        }
        ans1 += res1;
        ans2 += res2;
    }
    printf("%d %d\n", ans1, ans2);
    return 0;
}