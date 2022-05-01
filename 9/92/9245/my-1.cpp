#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 15;

int N, M;
int a[MAX_N];
vector<pair<int,int>> op;

void swp(int i, int j) {
    op.push_back(make_pair(i, j));
    swap(a[i], a[j]);
}
int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        if (a[i] != i) M = 2;
    }
    if (!M) return !printf("0 0\n");
    int x = N + 1, y = N + 2;
    a[x] = x, a[y] = y;
    for (int i = 1; i <= N; i ++) {
        if (a[i] == i) continue;
        for (swp(i, x); a[a[x]] != i; swp(a[x], x));
        swp(a[x], y), swp(i, y), swp(a[x], x);
    }
    if (a[x] != x) swp(x, y);
    printf("%d %d\n", M, (int)op.size());
    for (auto o: op) {
        printf("%d %d\n", o.first, o.second);
    }
    return 0;
}