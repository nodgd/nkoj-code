#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 30000 + 5;
const int MAX_H = 5000 + 5;

int N;
int tr[MAX_N]; //每个位置是否种了树，0表示没有，1表示种了
int H;
struct Request {
    int b, e, t;
} r[MAX_H];

bool operator < (Request a, Request b) {
    return a.e < b.e;
}

int main() {
    scanf("%d%d", &N, &H);
    for (int i = 1; i <= H; i ++) {
        scanf("%d%d%d", &r[i].b, &r[i].e, &r[i].t);
    }
    sort(r + 1, r + 1 + H);
    for (int i = 1; i <= H; i ++) {
        //先算已经种了多少树
        int t = 0;
        for (int j = r[i].b; j <= r[i].e; j ++) {
            t += tr[j];
        }
        if (t < r[i].t) {
            //还需要继续种
            t = r[i].t - t; //还需要t棵
            for (int j = r[i].e; j >= r[i].b && t > 0; j --) {
                //如果tr[j] == 0就在这里种1棵树
                t -= 1 - tr[j]; 
                tr[j] = 1;
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        ans += tr[i];
    }
    printf("%d\n", ans);
    return 0;
}