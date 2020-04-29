#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, a[MAX_N];

int main() {
    scanf("%d", &N);
    int a_min = 999999999;
    int a_max = 0;
    for (int i = 1, a; i <= N; i ++) {
        scanf("%d", &a);
        a_min = a_min > a ? a : a_min;
        a_max = a_max < a ? a : a_max;
    }
    printf("%.2lf\n", (a_max - a_min) * 1.0 / (N - 1));
    return 0;
}