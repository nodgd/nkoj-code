#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
char ez[MAX_N], s[MAX_N];
int q[MAX_N], qh, qt, vis[MAX_N], fath[MAX_N];
vector<int> ans;

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, j = 2; i <= M; i ++) {
        int x, y;
        scanf("%d%d%s", &x, &y, ez + (j >> 1));
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    scanf("%s", s + 1);
    

    for (int i = 1; i <= N; i ++) fath[i] = i;
    qh = qt = 0;
    for (int i = 1; i <= M; i ++) {
        int x = ey[i << 1 | 1], y = ey[i << 1];
        if (ez[i] == s[x] && ez[i] == s[y]) {
            int fx = get_fath(x), fy = get_fath(y);
            if (fx != fy) {
                ans.push_back(i);
                fath[fy] = fx;
                if (!vis[x]) vis[x] = 1, q[qt ++] = x;
                if (!vis[y]) vis[y] = 1, q[qt ++] = y;
            }
        }
    }
    while (qh != qt) {
        int x = q[qh ++];
        for (int j = elast[x], y; j; j = enext[j]) {
            if (ez[j >> 1] != s[x] && ez[j >> 1] == s[y = ey[j]]) {
                int fx = get_fath(x), fy = get_fath(y);
                if (fx != fy) {
                    ans.push_back(j >> 1);
                    fath[fy] = fx;
                }
                if (!vis[y]) vis[y] = 1, q[qt ++] = y;
            }
        }
    }
    if (qh != N) printf("No\n"), exit(0);
    for (int i = 1; i <= M; i ++) {
        int x = ey[i << 1 | 1], y = ey[i << 1];
        int fx = get_fath(x), fy = get_fath(y);
        if (fx != fy) {
            ans.push_back(i);
            fath[fy] = fx;
        }
    }
    assert(ans.size() == N - 1);
    printf("Yes\n");
    for (int i = 0; i < N - 1; i ++) {
        printf("%d%c", ans[i], i + 1 < N - 1 ? ' ' : '\n');
    }
    return 0;
}