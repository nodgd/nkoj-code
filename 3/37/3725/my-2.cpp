#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000000 + 5;

char a[MAX_N];  //读入括号序列
char s[MAX_N];  //栈的数组
int top;        //栈顶

int main() {
    scanf("%s", a);
    for (int i = 0; a[i]; i ++) {
        if (a[i] == '(' || 
            a[i] == '[' ||
            a[i] == '{' ||
            a[i] == '<') {
            s[top ++] = a[i];   //左括号入栈
        } else if (top == 0) {  //右括号和栈顶比较，先判空
            printf("yES\n");
            return 0;
        } else if (
            a[i] == ')' && s[top - 1] == '(' ||
            a[i] == ']' && s[top - 1] == '[' ||
            a[i] == '}' && s[top - 1] == '{' ||
            a[i] == '>' && s[top - 1] == '<') {
            top --; //能和栈顶匹配，出栈
        } else {
            printf("yES\n");    //不能和栈顶匹配，不合法
            return 0;
        }
    }
    if (top == 0) {
        printf("Yes\n");
    } else {
        printf("yES\n");
    }
    return 0;
}