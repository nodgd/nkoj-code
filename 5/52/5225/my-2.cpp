#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;

int N, M;
long long a[MAX_N], c[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &a[i]);
    }
    sort(a + 1, a + 1 + N);

    //先来算从大到小合并
    //因为要两轮合并，所以合并的过程，不能修改a数组
    long long b = a[N];
    for (int i = N - 1; i >= 1; i --) {
        b = a[i] * b + 1;
    }
    //剩下的数就是b

    M = 0;  //c数组是空的
    for (int i = 1, j = 1; i <= N || j < M; ) {
        long long x, y;
        //先取一个最小数，写法和归并非常相似
        if (i <= N && (j > M || a[i] <= c[j])) {
            x = a[i ++];
        } else {
            x = c[j ++];
        }
        //再取一个最小数，相同
        if (i <= N && (j > M || a[i] <= c[j])) {
            y = a[i ++];
        } else {
            y = c[j ++];
        }
        //合并，放到c的末尾
        c[++ M] = x * y + 1;
    }
    //合并了N-1次
    //每合并一次，都把一个数放进c数组
    //最后剩下的数是c[N - 1]

    printf("%lld\n", c[N - 1] - b);
    return 0;
}