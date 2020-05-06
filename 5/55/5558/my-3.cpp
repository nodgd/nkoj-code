#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, a[MAX_N], r[MAX_N];
stack<int> s;   
//从右到左的算法，栈里单调递减，不允许重复，存储数组下标

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    a[N + 1] = 2e9;
    s.push(N + 1);
    for (int i = N; i >= 1; i --) {
        while (!s.empty() && a[s.top()] <= a[i]) {
            s.pop();
        }
        r[i] = s.top();
        s.push(i);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d ", r[i] - i - 1);
    }
    printf("\n");
    return 0;
}