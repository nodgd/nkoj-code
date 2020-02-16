#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500 + 5;

int N, a[MAX_N], aa[MAX_N], sum_a;
int check_result[MAX_N];    //0没算过   1不行   2行
int b[MAX_N], tb[MAX_N], ans;

int check(int x) {   //1不行  2行
    if (sum_a - x & 1) {
        return 1;
    }
    if (check_result[x]) {
        return check_result[x];
    }
    for (int i = 1, k = 0; i <= N; i ++) {
        k |= aa[i] == x;
        b[i] = aa[i + k];
    }
    for (int i = N; i >= 1; i --) {
        if (!b[i]) {
            return 2;
        }
        if (i <= b[i] || b[i - b[i]] <= 0) {
            return 1;
        }
        for (int j = 1; j <= b[i]; j ++) {
            b[i - j] --;
        }
        for (int j0 = 1, j1 = i - b[i], k = 1; k < i; ) {
            if (j0 < i - b[i] && (j1 >= i || b[j0] < b[j1])) {
                tb[k ++] = b[j0 ++];
            } else {
                tb[k ++] = b[j1 ++];
            }
        }
        for (int k = 1; k < i; k ++) {
            b[k] = tb[k];
        }
    }
    return 2;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N + 1; i ++) {
        scanf("%d", &a[i]);
        aa[i] = a[i];
        sum_a += a[i];
    }
    sort(aa + 1, aa + 1 + N + 1);
    for (int i = 1; i <= N + 1; i ++) {
        check_result[a[i]] = check(a[i]);
        ans += check_result[a[i]] == 2;
    }
    printf("%d\n", ans);
    for (int i = 1; i <= N + 1; i ++) {
        if (check_result[a[i]] == 2) {
            printf("%d\n", i);
        }
    }
    return 0;
}