#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, n1, n2;
long long Z;    //中途的血量可能超过int范围
struct Mon {
    int d, a;
} x[MAX_N], y[MAX_N];

bool cmp1(Mon a, Mon b) {
    //能加血的怪，扣血少的优先
    return a.d < b.d;
}
bool cmp2(Mon a, Mon b) {
    //会扣血的怪，回血多的优先
    return a.a > b.a;
}

int main() {
    scanf("%d%lld", &N, &Z);
    for (int i = 1; i <= N; i ++) {
        int d, a;
        scanf("%d%d", &d, &a);
        if (d < a) {    //能加血的怪
            x[++ n1].d = d;
            x[n1].a = a;
        } else {
            y[++ n2].d = d;
            y[n2].a = a;
        }
    }
    sort(x + 1, x + 1 + n1, cmp1);
    sort(y + 1, y + 1 + n2, cmp2);

    //模拟打怪过程
    for (int i = 1; i <= n1; i ++) {
        if (Z <= x[i].d) {
            printf("NIE\n");
            return 0;
        }
        Z -= x[i].d;
        Z += x[i].a;
    }
    for (int i = 1; i <= n2; i ++) {
        if (Z <= y[i].d) {
            printf("NIE\n");
            return 0;
        }
        Z -= y[i].d;
        Z += y[i].a;
    }
    printf("TAK\n");
    return 0;
}