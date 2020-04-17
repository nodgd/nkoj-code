#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500 + 5;
int M, N;
bool b[MAX_N];  //false表示时间没有被占用，true表示被占了
pair<int, int> a[MAX_N];
//a[i].first 是扣钱
//a[i].second是期限

int main() {
    scanf("%d%d", &M, &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i].second);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i].first);
    }
    sort(a + 1, a + 1 + N); //扣钱从小到大排序
    for (int i = N; i >= 1; i --) {//扣钱从大到小的顺序枚举游戏
        M -= a[i].first;    //先把钱扣了
        for (int j = a[i].second; j >= 1; j --) {
            if (b[j] == false) {
                b[j] = true;    //在j时刻把游戏i完成了
                M += a[i].first;
                break;
            }
        }
    }
    printf("%d\n", M);
    return 0;
}