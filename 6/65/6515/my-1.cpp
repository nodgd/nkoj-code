#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500 + 5;
const int P = 1000000007;

int f[MAX_N][MAX_N], sf[MAX_N][MAX_N];

int main() {
    int W, H;
    scanf("%d%d", &W, &H);
    f[0][0] = sf[0][0] = 1;
    for (int w = 1; w <= W; w ++) {
        for (int h = 1; h <= w; h ++) {
            for (int w0 = w - 1; w0 >= w - 1 - w0; w0 --) {
                f[w][h] = (f[w][h] + 1ll * f[w0][h - 1] * sf[w - 1 - w0][min(w - 1 - w0, h - 1)]) % P;
            }
            sf[w][h] = (sf[w][h - 1] + f[w][h]) % P;
        }
    }
    printf("%d\n", f[W][H]);
    return 0;
}