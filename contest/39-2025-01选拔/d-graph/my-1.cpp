#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;

int nb, nw;
long long ans1, ans2, ans0;
int db[MAX_N], dw[MAX_N];
char e[MAX_N];

int main() {
    scanf("%d%d", &nb, &nw);
    for (int i = 1; i <= nb; i ++) {
        scanf("%s", e + 1);
        for (int j = 1; j <= nw; j ++) {
            (e[j] == '1' ? db[i] : dw[j]) ++;
        }
    }
    sort(db + 1, db + 1 + nb);
    sort(dw + 1, dw + 1 + nw);
    for (int i = 1; i <= nb; i ++) {
        ans1 += db[i] * (nb - i);
        ans2 += db[i] * (i - 1);
        ans0 += (nw - db[i]) * (nw - db[i] - 1) / 2;
    }
    for (int i = 1; i <= nw; i ++) {
        ans1 += dw[i] * (nw - i);
        ans2 += dw[i] * (i - 1);
        ans0 += (nb - dw[i]) * (nb - dw[i] - 1) / 2;
    }
    printf("%lld %lld\n", ans1 - ans0, ans2 - ans0);
    return 0;
}