#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N;
struct Segment {
    int x, y;
    // bool operator < (const Segment s) const {   //成员运算符
    //     return y < s.y;
    // }
    // friend bool operator < (const Segment a, const Segment b) {  //友元运算符
    //     return a.y < b.y;
    // }
} s[MAX_N];

bool operator < (Segment a, Segment b) {    //外部函数运算符
    return a.y < b.y;
}
//各种重载运算符，效果都一样，看你喜欢哪个就写哪个

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &s[i].x, &s[i].y);
    }
    sort(s + 1, s + 1 + N);
    int ans = 0;    //已经有几个摄像头
    int p = -1;     //上个摄像头的位置
    for (int i = 1; i <= N; i ++) {
        if (p < s[i].x) {   //如果上个摄像头 不在 当前线段 里面
            ans ++;
            p = s[i].y;
        }
    }
    printf("%d\n", ans);
    return 0;
}