#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int N, cnt[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1, x; i <= N; i ++) {
        scanf("%d", &x);
        cnt[x] ++;
    }
    int s = cnt[2] * 2 + cnt[3] * 3 + cnt[4] * 4 + cnt[5] * 5;
    for (int i = 0; i <= N; i ++) {
        if (s * 2 >= N * 9) {
            printf("%d\n", i);
            break;
        }
        for (int j = 2; j < 5; j ++) {
            if (cnt[j]) {
                cnt[j] --;
                cnt[5] ++;
                s += 5 - j;
                break;
            }
        }
    }
    return 0;
}