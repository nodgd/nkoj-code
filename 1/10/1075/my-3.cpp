#include <bits/stdc++.h>

using namespace std;

int N;
char op[20];    //数字x左边的符号是op[x]

void check() {  //验证如果和为零，输出当前方案
    int ans = 0;
    int x = 1;      //当前这坨空格的数字，合在一起是多少
    char xop = '+'; //x左边的符号
    for (int i = 2; i <= N; i ++) {
        if (op[i] == ' ') {
            x = x * 10 + i;  
            //如果题目的N>=10，则需要判断拼接时乘10还是乘100：
            //x = x * (i < 10 ? 10 : 100) + i;  
        } else {
            ans += xop == '+' ? x : -x;   //把上一段数据算出来
            x = i;
            xop = op[i];
        }
    }
    ans += xop == '+' ? x : -x;   //把最后一段数据算出来
    
    if (ans == 0) {
        printf("1");
        for (int i = 2; i <= N; i ++) {
            printf("%c%d", op[i], i);
        }
        printf("\n");
    }
}

void dfs(int i) {
    if (i > N) {
        check();
        return;
    }
    op[i] = ' ';    dfs(i + 1);
    op[i] = '+';    dfs(i + 1);
    op[i] = '-';    dfs(i + 1);
}

int main() {
    scanf("%d", &N);
    dfs(2);
    return 0;
}