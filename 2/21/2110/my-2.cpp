#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 100 + 5;
const int MAX_K = 26 + 5;
const int MAX_S = 160 + 5;

struct Point {
    int x, y;
    Point(int x_ = 0, int y_ = 0) { x = x_; y = y_; }
};
bool operator < (Point a, Point b) {
    return a.x < b.x || (a.x == b.x && a.y < b.y);
}

int N, M;               //星空的规模
char a[MAX_N][MAX_N];   //存储输入的星空，并用将星座标记为小写字母
int K;                  //不同的星座数量
int b_size[MAX_K];      //每个不同星座的星数量
Point b[MAX_K][MAX_S];  //每个不同星座的星坐标，第二维的数组下标从0开始
int q_size;             //本次BFS找到的星数量
Point q[MAX_S];         //本次BFS找到的星坐标，数组下标从0开始

void bfs(int x0, int y0) {//采用手写队列，将全局的q[]数组直接用作队列，BFS结束后q[]数组里就是所有星的坐标
    int dx[8] = {-1, -1, -1,  0,  0,  1,  1,  1}, dy[8] = {-1,  0,  1, -1,  1, -1,  0,  1};
    int qhead = 0, qtail = 1;
    q[0] = Point(x0, y0);
    a[x0][y0] = '2';
    while (qhead != qtail) {
        Point u = q[qhead ++];
        for (int i = 0; i < 8; i ++) {
            Point v(u.x + dx[i], u.y + dy[i]);
            if (a[v.x][v.y] == '1') { //甚至都不用判断超出范围
                a[v.x][v.y] = '2';
                q[qtail ++] = v;
            }
        }
    }
    q_size = qtail;
}

bool check(int k) {//判断星座b[k][..]和星座q[..]是否相同，其中b[k][..]星座已排序
    if (b_size[k] != q_size) {  //坐标数量不同
        return false;
    }
    bool ok = false;    //无论是否相同，都要翻转两次旋转四次，保证q数组顺序变化但坐标不变
    for (int i = 0; i < 2; i ++) {      //翻转两次
        for (int j = 0; j < 4; j ++) {  //旋转四次
            if (!ok) {
                sort(q, q + q_size);
                bool flag = true;
                for (int p = 0; p < q_size && flag; p ++) {//判断减去首个坐标后b[k][..]和q[..]是否完全相同
                    flag = b[k][p].x - b[k][0].x != q[p].x - q[0].x || b[k][p].y - b[k][0].y != q[p].y - q[0].y;
                }
                ok = flag;
            }
            for (int p = 0; p < q_size; p ++) { //顺时针旋转90度
                int t = q[p].x;
                q[p].x = q[p].y;
                q[p].y = -t;//坐标是负数不影响判断
            }
        }
        for (int p = 0; p < q_size; p ++) { //沿水平轴翻转
            q[p].x = -q[p].x;
        }
    }
    return ok;
}

int main() {
    scanf("%d%d", &M, &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);//读入
    }
    K = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1, k; j <= M; j ++) {
            if (a[i][j] == '1') {//如果发现一个新的星座
                bfs(i, j);
                for (k = 0; k < K && !check(k); k ++);//q[..]星座与b[k][..]相同，或者是新的星座
                if (k == K) {//如果是新的星座，放入b[k][..]中
                    b_size[k] = q_size;
                    sort(q, q + q_size);
                    for (int p = 0; p < q_size; p ++) {
                        b[k][p] = q[p];
                    }
                    K ++;
                }
                for (int p = 0; p < q_size; p ++) {//用小写字母填满星座
                    a[q[p].x][q[p].y] = 'a' + k;
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%s\n", a[i] + 1);
    }
    return 0;
}