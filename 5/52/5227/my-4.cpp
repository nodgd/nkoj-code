#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N;
struct Segment {
    int x, y;
} s[MAX_N];

bool operator < (Segment a, Segment b) {
    return a.y < b.y;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &s[i].x, &s[i].y);
    }
    sort(s + 1, s + 1 + N);
    int ans = 0;    //已经选了几个
    int p = 0;      //上一个摄像头的右端点
    for (int i = 1; i <= N; i ++) {
        if (p <= s[i].x) {  //能选就选
            ans ++;
            p = s[i].y;
        }
    }
    printf("%d\n", ans);
    return 0;
}