#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_R = 100 + 5;

int N, R;
int t[MAX_N];   //每个人打水的时间
int T[MAX_R];   //每个水龙头的时间

int main() {
    scanf("%d%d", &N, &R);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &t[i]);
    }
    sort(t + 1, t + 1 + N); //把所有人按时间递增排序

    int ans = 0;
    int j = 1;      //第i个人在第j个水龙头
    for (int i = 1; i <= N; i ++) {
        T[j] += t[i];
        ans += T[j];
        if (++ j > R) { //转了一圈有从头开始
            j = 1;
        }
    }

    printf("%d\n", ans);
    return 0;
}