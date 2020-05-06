#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, a[MAX_N], r[MAX_N];
stack<int> s;   
//从左到右的算法，栈里单调递减，允许重复，存放数组下标

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    a[N + 1] = 2e9;
    for (int i = 1; i <= N + 1; i ++) {
        while (!s.empty() && a[s.top()] < a[i]) {
            r[s.top()] = i;
            s.pop();
        }
        s.push(i);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d ", r[i] - i - 1);
    }
    printf("\n");
    return 0;
}