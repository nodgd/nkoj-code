#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_E = 30000 + 5;

int N;
int E, ey[MAX_E], enext[MAX_E], elast[MAX_E];
int lin[MAX_E], vis[MAX_E], vis_;

int hungary(int u) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (vis[v] != vis_) {
            vis[v] = vis_;
            if (!lin[v] || hungary(lin[v])) {
                lin[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int solve() {
    int res = 0;
    for (int i = 1; i <= N; i ++) {
        lin[i] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        vis_ ++;
        res += hungary(i);
    }
    return res;
}

int main() {
    int n;
    scanf("%d", &n);
    int l = 1, r = 2000;
    for (int i = 2; i <= r; i ++) {
        for (int k = ceil(sqrt(i + 1)) + 0.1; k * k < i + i; k ++) {
            int j = k * k - i;
            if (1 <= j && j < i) {
                // printf("i=%d,j=%d\n", i, j);
                ey[++ E] = j;
                enext[E] = elast[i];
                elast[i] = E;
            }
        }
    }
    while (l < r) {
        N = l + r + 1 >> 1;
        if (N - solve() <= n) {
            l = N;
        } else {
            r = N - 1;
        }
    }
    printf("%d\n", l);
    return 0;
}