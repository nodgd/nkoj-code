#include <cstdio>

using namespace std;

int cnt[15];
void solve(int n, int m, int i) {
    for (int j = 0; j < n / m; j ++) cnt[j] += m;                   //00000到_9999的最高位
    for (int j = 0; j <= 9; j ++) cnt[j] += n / m * i * (m / 10);   //00000到_9999的低位
    cnt[n / m] += n % m + 1;                                        //_0000到_____的最高位
    if (m > 1) solve(n % m, m / 10, i - 1);                         //_0000到_____的低位
}
int main() {
    int n, m = 1000000000, i = 9;
    scanf("%d", &n);
    for ( ; m > n; m /= 10) i --;                                   //计算初始m和i
    solve(n, m, i);                                                 //递归计算
    for (; m > 0; m /= 10) cnt[0] -= m;                             //消除前导0
    for (int i = 0; i <= 9; i ++) printf("%d\n", cnt[i]);           //输出
    return 0;
}
