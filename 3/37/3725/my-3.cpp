#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000000 + 5;

char a[MAX_N];  //读入括号序列
char s[MAX_N];  //栈的数组
int top;        //栈顶
int b[128];     //符号辅助

int main() {
    b['('] = 1;     b[')'] = -1;
    b['['] = 2;     b[']'] = -2;
    b['{'] = 3;     b['}'] = -3;
    b['<'] = 4;     b['>'] = -4;
    scanf("%s", a);
    for (int i = 0; a[i]; i ++) {
        if (b[a[i]] > 0) {
            s[top ++] = a[i];   //左括号入栈
        } else if (top == 0 || b[a[i]] + b[s[top - 1]] != 0) {  
            printf("yES\n");    //右括号，如果栈空了or与栈顶不匹配，不合法
            return 0;
        } else {
            top --;             //能和栈顶匹配，出栈
        }
    }
    if (top == 0) {
        printf("Yes\n");
    } else {
        printf("yES\n");
    }
    return 0;
}