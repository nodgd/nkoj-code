#include <cstdio>
#include <cstring>

using namespace std;

int len, N;
char n[15];
int power10[15];
long long cnt[15];

int main() {
    scanf("%s", n);
    sscanf(n, "%d", &N);
    len = strlen(n);
    power10[0] = 1;
    for (int i = 1; i <= len ; i++) {
        power10[i] = power10[i - 1] * 10;
    }
    for (int i = 0; i < len; i ++) {
        // printf("%d\n", i);
        for (int j = i == 0; j < n[i] - '0'; j ++) {
            cnt[j] += power10[len - i - 1];
        }
        // for (int k = 0; k <= 9; k ++) {
        //     printf("%lld%c", cnt[k], k < 9 ? ' ' : '\n');
        // }
        cnt[n[i] - '0'] += N % power10[len - i - 1] + 1;
        // for (int k = 0; k <= 9; k ++) {
        //     printf("%lld%c", cnt[k], k < 9 ? ' ' : '\n');
        // }
        if (i != len - 1) {
            for (int j = 0; j <= 9; j ++) {
                cnt[j] += 1ll * (n[i] -'0') * (len - i - 1) * power10[len - i - 2];
            }
            if (i == 0) {
                for (int j = 1; j < len; j ++) {
                    cnt[0] -= power10[len - j - 1];
                }
            }
        }
        // for (int k = 0; k <= 9; k ++) {
        //     printf("%lld%c", cnt[k], k < 9 ? ' ' : '\n');
        // }
    }
    // printf("\n\n\n");
    for (int i = 0; i <= 9; i ++) {
        printf("%lld\n", cnt[i]);
    }
    return 0;
}