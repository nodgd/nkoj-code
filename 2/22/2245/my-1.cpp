#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;

int N;
struct Point {
    int x, y;
} p[MAX_N];
bool operator < (const Point &a, const Point &b) {
    return a.x < b.x || a.x == b.x && a.y < b.y;
}
Point operator - (const Point &a, const Point &b) {
    return (Point) {a.x - b.x, a.y - b.y};
}
int operator * (const Point &a, const Point &b) {
    return a.x * b.y - b.x * a.y;
}
int operator % (const Point &a, const Point &b) {
    return a.x * b.x + a.y * b.y;
}
int dis2(const Point &a, const Point &b) {
    return (a - b) % (a - b);
}

int nu, cu[MAX_N];//上凸包，顺时针
int nd, cd[MAX_N << 1];//下凸包，逆时针
int cross(int i, int j, int k) {//向量叉乘判断p[i],p[j],p[k]的位置关系
    return (p[j] - p[i]) * (p[k] - p[i]);
}
void get_convex(int c[], int &n, int ty) {//ty=1求上凸包，ty=-1求下凸包
    c[n = 1] = 1;
    for (int i = 2; i <= N; i ++) {
        for (; n >= 2 && cross(c[n - 1], c[n], i) * ty <= 0; n --);
        c[++ n] = i;
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &p[i].x, &p[i].y);
    }
    sort(p + 1, p + 1 + N);
    get_convex(cd, nd, 1);//求上凸包
    get_convex(cu, nu, -1);//求下凸包
    for (int i = nu - 1; i >= 2; i --) {
        cd[++ nd] = cu[i];//合并成一圈凸包
    }
    for (int i = 1; i <= nd; i ++) {
        cd[nd + i] = cd[i];//翻倍变成两圈凸包
    }
    int ans = 0;
    for (int i = 1, j = 1; i <= nd; i ++) {//旋转卡壳找最远点对
        for (; j <= i || (p[cd[i + 1]] - p[cd[i]]) * (p[cd[j + 1]] - p[cd[j]]) > 0; j ++);
        ans = max(ans, dis2(p[cd[i]], p[cd[j]]));
        ans = max(ans, dis2(p[cd[i + 1]], p[cd[j]]));
    }
    printf("%d\n", ans);
    return 0;
}