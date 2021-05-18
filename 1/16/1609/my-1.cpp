#include <bits/stdc++.h>

using namespace std;

const int N = 64;
const int MAX_N = N + 5;

int M;
int d[MAX_N], e[MAX_N][MAX_N];
string ans;

void dfs_euler(int u) {
    for (int v = 1; v <= N; v ++) {
        while (e[u][v]) {
            e[u][v] --, e[v][u] --;
            dfs_euler(v);
        }
    }
    ans.push_back('A' - 1 + u);
}

int main() {
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        char s[5], x, y;
        scanf("%s", s);
        x = s[0] - 'A' + 1;
        y = s[1] - 'A' + 1;
        d[x] ++, d[y] ++;
        e[x][y] ++, e[y][x] ++;
    }
    int s = 0;
    for (int i = N; i >= 1; i --) s += d[i] & 1;
    if (s > 2) return printf("No Solution\n"), 0;
    if (s == 2) for (s = 1; s <= N && (~d[s] & 1); s ++);
    else for (s = 1; s <= N && !d[s]; s ++);
    dfs_euler(s);
    if (ans.length() != M + 1) return printf("No Solution\n"), 0;
    reverse(ans.begin(), ans.end());
    printf("%s\n", ans.c_str());
    return 0;
}