#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;
const int MAX_M = 20000 + 5;

int T, N, M;
int e[MAX_N][MAX_N];
int vis[MAX_N], fath[MAX_N];
int td[MAX_N][MAX_N];
vector<vector<int>> paths;

void dfs(int u, int fa) {
    vis[u] = 1;
    fath[u] = fa;
    for (int v = 1; v <= N; v ++) {
        if (e[u][v] && !vis[v]) {
            e[u][v] = e[v][u] = 2;
            dfs(v, u);
        }
    }
}
vector<int> get_path(int x, int y) {
    vector<int> px, py;
    while (x != y) {
        if (fath[x] && td[x][y] == td[fath[x]][y] + 1) {
            px.push_back(x);
            x = fath[x];
        } else {
            py.push_back(y);
            y = fath[y];
        }
    }
    px.push_back(x);
    for (; py.size(); py.pop_back()) { 
        px.push_back(py.back());
    }
    return px;
}

void solve_output() {
    if (paths.size() == 0) {
        printf("1\n");
        printf("0\n");
    } else {
        printf("%d\n", (int)paths[0].size());
        printf("%d\n", (int)paths.size());
        for (auto &p: paths) {
            int y = 0;
            for (int x: p) {
                printf("%d ", x);
                if (y) assert(e[x][y]);
                y = x;
            }
            printf("\n");
        }
    }
    paths.clear();
}
void solve1() {
    for (int x = 1; x <= N; x ++) {
        for (int y = x + 1; y <= N; y ++) {
            if (e[x][y] || td[x][y] != 2) continue;
            e[x][y] = e[y][x] = 3;
            vector<int> pth = get_path(x, y);
            paths.push_back(pth);
        }
    }
    solve_output();
}
void solve2() {
    int D = -1, Dx = -1, Dy = -1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (D < td[i][j]) {
                D = td[i][j];
                Dx = i, Dy = j;
            }
        }
    }
    int Dp = D + 1 >> 1;

    // printf("D=%d, Dx=%d, Dy=%d, Dp=%d\n", D, Dx, Dy, Dp);

    for (int x = 1; x <= N; x ++) {
        for (int y = x + 1; y <= N; y ++) {
            if (e[x][y]) continue;
            e[x][y] = e[y][x] = 4;
            if (td[x][y] >= Dp) {
                vector<int> px = get_path(x, y), pth;
                int pn = px.size() - 1, dp = Dp;
                for (int i = 0; i <= pn; i ++) {
                    pth.push_back(px[i]);
                    if (pn - i > dp) i ++;
                    dp --;
                }
                paths.push_back(pth);
            } else {
                if (td[Dx][x] + td[Dx][y] < td[Dy][x] + td[Dy][y]) swap(Dx, Dy);

                // printf("x=%d,y=%d, Dx=%d\n", x, y, Dx);

                vector<int> px, py, pd;
                px = get_path(x, Dx);
                py = get_path(y, Dx);
                if (px[0] != x) reverse(px.begin(), px.end());
                if (py[0] != y) reverse(py.begin(), py.end());

                for (; px.size() && py.size() && px.back() == py.back(); ) {
                    pd.push_back(px.back());
                    px.pop_back();
                    py.pop_back();
                }
                if (px.size() > py.size()) px.swap(py);

                // printf("px=");
                // for (int x: px) printf("%d,", x);
                // printf("\n");
                // printf("py=");
                // for (int x: py) printf("%d,", x);
                // printf("\n");
                // printf("pd=");
                // for (int x: pd) printf("%d,", x);
                // printf("\n");
                // printf("Dp=%d\n", Dp);

                while (px.size() + py.size() < Dp + 1) {
                    px.push_back(pd.back());
                    pd.pop_back();
                    px.swap(py);
                }
                
                // printf("px=");
                // for (int x: px) printf("%d,", x);
                // printf("\n");
                // printf("py=");
                // for (int x: py) printf("%d,", x);
                // printf("\n");
                // printf("pd=");
                // for (int x: pd) printf("%d,", x);
                // printf("\n");

                for (; py.size(); py.pop_back()) {
                    px.push_back(py.back());
                }
                paths.push_back(px);
                // printf("final: px=");
                // for (int x: px) printf("%d,", x);
                // printf("\n\n\n");
            }
        }
    }
    solve_output();
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                e[i][j] = 0;
            }
            fath[i] = 0;
            vis[i] = 0;
        }
        for (int i = 1; i <= M; i ++) {
            int x, y;
            scanf("%d%d", &x, &y);
            e[x][y] = e[y][x] = 1;
        }
        dfs(1, 0);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                td[i][j] = e[i][j] == 2 ? 1 : 123456;
            }
            td[i][i] = 0;
        }
        for (int k = 1; k <= N; k ++) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= N; j ++) {
                    td[i][j] = min(td[i][j], td[i][k] + td[k][j]);
                }
            }
        }
        
        // for (int i = 1; i <= N; i ++) {
        //     printf("fath[%d]=%d\n", i, fath[i]);
        // }
        // for (int i = 1; i <= N; i ++) {
        //     for (int j = 1; j <= N; j ++) {
        //         printf("%d ", td[i][j]);
        //     }
        //     printf(" = td\n");
        // }

        printf("2\n");
        solve1();
        solve2();
    }
    return 0;
}