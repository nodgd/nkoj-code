#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, L;
struct Segment {
    int x, y;
} s[MAX_N];

bool operator < (Segment a, Segment b) {
    return a.x < b.x;
}

int main() {
    scanf("%d%d", &N, &L);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &s[i].x, &s[i].y);
    }
    sort(s + 1, s + 1 + N);
    int ans = 0;    //已选多少摄像头
    int p = 0;      //已覆盖区域的右端点
    int pp = 0;     //能接续的最远右端点，代表候选线段
    for (int i = 1; i <= N && p < L; i ++) {    //如果已经把[0,L]都覆盖了，就停止
        if (p >= s[i].x) {  //能接续
            pp = max(pp, s[i].y);
        } else if (pp >= s[i].x) {  //接不上，但候选线段能接上
            ans ++;
            p = pp;
            pp = max(pp, s[i].y);
        } else {    //把候选选中，也接不上
            break;
        }
    }
    if (p >= L) {
        printf("%d\n", ans);
    } else if (pp >= L) {
        printf("%d\n", ans + 1);
    } else {
        printf("-1\n");
    }
    return 0;
}