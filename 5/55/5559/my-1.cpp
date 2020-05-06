#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, M, C, a[MAX_N], flag = 0;
deque<int> qmax, qmin;  
//qmax是用来找最大的，单调递减，队列里存储数组下标

int main() {
    scanf("%d%d%d", &N, &M, &C);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);

        //操作qmax
        while (!qmax.empty() && a[qmax.back()] < a[i]) {
            qmax.pop_back();
        }
        qmax.push_back(i);
        if (qmax.front() <= i - M) {
            qmax.pop_front();
        }

        //操作qmin
        while (!qmin.empty() && a[qmin.back()] > a[i]) {
            qmin.pop_back();
        }
        qmin.push_back(i);
        if (qmin.front() <= i - M) {
            qmin.pop_front();
        }

        //检查 a[i - M + 1] 到 a[i] 这一段
        if (i >= M && a[qmax.front()] - a[qmin.front()] <= C) {
            printf("%d\n", i - M + 1);
            flag = 1;
        }
    }
    if (flag == 0) {
        printf("NONE\n");
    }
    return 0;
}