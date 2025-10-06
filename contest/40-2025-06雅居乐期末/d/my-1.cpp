#include <bits/stdc++.h>

using namespace std;

int N, Y, a[2005];

void init() {
    for (int i = 1; i <= Y; i ++) a[i] = 1;
}

void out() {
    for (int i = Y; i >= 1; i --) cout << a[i];
    cout << endl;
}

void nxt() {
    int i, c = 0;
    for (i = 1; a[i] <= a[i + 1]; i ++) c += a[i];
    // 找到最低的满足a[i]=1且a[i+1]=0的，顺便统计出低位"1"的个数
    // 将第i位升到第i+1位，然后将低位重新赋值
    a[i] = 0, a[i + 1] = 1;
    for (int j = 1; j <= c; j ++) a[j] = 1;
    for (int j = c + 1; j < i; j ++) a[j] = 0;
    // 别忘了记录当前总位数Y
    if (Y < i + 1) Y = i + 1;
}

int main() {
    cin >> N >> Y;
    init();// 初始化一个Y位全是1的二进制整数
    for (int i = 1; i <= N; i ++) {
        out();// 输出一行
        nxt();// 找下一个
    }
    return 0;
}