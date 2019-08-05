#include <iostream>
#include <cstdio>
#include <string>
#include <cstring>

using namespace std;

void all_char() {

    //声明
    char a[20] = {'a', 'b', 'c', 'd', 'e'};
    char b[20] = "abcxy";
    
    //输入（以空格或换行间隔）
    cin >> a;
    scanf("%s", a);

    //输入（只以换行间隔）
    scanf("%[^\n]\n", a);
    gets(a);
    cin.getline(a, sizeof(a));
    
    //输出
    cout << a;
    printf("%s", a);
    puts(a);//会自动加上1个换行符

    //求长度
    int len = strlen(a);

    //拼接内容
    strcat(a, b);
    strncat(a, b, 2);

    //比较字典序大小
    strcmp(a, b);

    //复制内容
    strcpy(a, b);
    strncpy(a, b, 2);//不会自动添加空字符
}

void all_string() {

    //声明
    string a = "abcde";
    char bb[20] = "abcpq";
    string b = bb;

    //赋值
    a = "abc";
    a = bb;

    //单个字符赋值
    a[0] = 'A';

    //输入（以空格或换行间隔）
    cin >> a;

    //输入（只以换行间隔）
    getline(cin, a);

    //输出
    cout << a;
    printf("%s", a.c_str());
    puts(a.c_str());//会自动加上1个换行符

    //

    //求长度
    int len = a.length();
    int len_ = a.size();


}



int main() {

    int a;
    scanf("%x", &a);

    cout << a;

    return 0;
}