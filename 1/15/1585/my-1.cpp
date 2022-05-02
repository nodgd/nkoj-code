#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, C;
int h0, h1, f_[2][105], *f0 = f_[0], *f1 = f_[1];

int main() {
    scanf("%d%d", &N, &C);
    scanf("%d", &h0);
    for (int j = h0; j <= 100; j ++) {
        f0[j] = (j - h0) * (j - h0);
    }
    for (int i = 2; i <= N; i ++) {
        scanf("%d", &h1);
        for (int j = h1, k = h0; j <= 100; j ++) {
            for (; k < 100 && f0[k] + C * abs(j - k) > f0[k + 1] + C * abs(j - k - 1); k ++);
            f1[j] = f0[k] + C * abs(j - k) + (j - h1) * (j - h1);
        }
        // printf("i=%d,h=%d, f=", i, h1);
        // for (int j = h1; j <= 100; j ++) {
        //     printf("%d,", f1[j]);
        // }
        // printf("\n");
        swap(h0, h1), swap(f0, f1);
    }
    for (int j = h0 + 1; j <= 100; j ++) {
        f0[j] = min(f0[j], f0[j - 1]);
    }
    printf("%d\n", f0[100]);
    return 0;
}