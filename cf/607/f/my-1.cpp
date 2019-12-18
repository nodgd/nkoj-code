#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;

int N, M;
int a[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];

int main() {
    int T;
    scanf("%d", &T);
    while (T --) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        for (int i = 1, w; i <= N; i ++) {
            scanf("%d", &w);
            a[i] = w - a[i];
        }
        for (int i = 1, j = 1; i < N; i ++) {
            int x, y;
            scanf("%d%d", &x, &y);
            ey[j] = y;
            enext[j] = elast[x];
            elast[x] = j ++;
            ey[j] = x;
            enext[j] = elast[y];
            elast[y] = j ++;
        }
        


        











        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
        }
    }
    return 0;
}