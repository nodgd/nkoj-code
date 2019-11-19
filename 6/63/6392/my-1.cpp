#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10 + 5;
const int MAX_V = 600 + 5;
const int MAX_E = 4400 + 5;
const int INF32 = 999999999;

int N, M, Q, V, E;
char mp[MAX_N * 3][MAX_N * 4];
int id[6][MAX_N][MAX_N];
int ey[MAX_E], enext[MAX_E], elast[MAX_V];
int dis[MAX_V][MAX_V], q[MAX_V], qhead, qtail;

inline int get_face_id(char f) {
    if (f == 'U') return 0;
    else if (f == 'L') return 1;
    else if (f == 'F') return 2;
    else if (f == 'R') return 3;
    else if (f == 'B') return 4;
    else if (f == 'D') return 5;
    else return -1;
}

void add_edge(int x, int y) {
    if (x && y) {
        ey[++ E] = y;
        enext[E] = elast[x];
        elast[x] = E;
        ey[++ E] = x;
        enext[E] = elast[y];
        elast[y] = E;
    }
}

int read_format() {
    char sf[3];
    int f, x, y;
    scanf("%s%d%d", sf, &x, &y);
    f = get_face_id(sf[0]);
    return id[f][x][y];
}

void init_graph() {
    static int dx_[] = {0, 1, 1, 1, 1, 2};
    static int dy_[] = {0, 0, 1, 2, 3, 0};
    //分配编号
    for (int f = 0; f < 6; f ++) {
        int dx = dx_[f] * N;
        int dy = dy_[f] * N;
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                if (mp[x + dx][y + dy] == '1') {
                    id[f][x][y] = ++ V;
                }
            }
        }
    }
    //面内连边
    for (int f = 0; f < 6; f ++) {
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                add_edge(id[f][x][y], id[f][x + 1][y]);
                add_edge(id[f][x][y], id[f][x][y + 1]);
            }
        }
    }
    //面间连边
    for (int x = 1; x <= N; x ++) {
        add_edge(id[0][N][x], id[1][1][x]);         //U-L
        add_edge(id[0][x][N], id[2][1][N + 1 - x]); //U-F
        add_edge(id[0][1][x], id[3][1][N + 1 - x]); //U-R
        add_edge(id[0][x][1], id[4][1][x]);         //U-B
        add_edge(id[1][x][N], id[2][x][1]);         //L-F
        add_edge(id[2][x][N], id[3][x][1]);         //F-R
        add_edge(id[3][x][N], id[4][x][1]);         //R-B
        add_edge(id[4][x][N], id[1][x][1]);         //B-L
        add_edge(id[5][1][x], id[1][N][x]);         //D-L
        add_edge(id[5][x][N], id[2][N][x]);         //D-F
        add_edge(id[5][N][x], id[3][N][N + 1 - x]); //D-R
        add_edge(id[5][x][1], id[4][N][N + 1 - x]); //D-B
    }
}

void bfs(int st) {
    int* d = dis[st];
    qhead = 0;
    qtail = 1;
    q[0] = st;
    for (int i = 1; i <= V; i ++) {
        d[i] = INF32;
    }
    d[st] = 0;
    while (qhead != qtail) {
        int u = q[qhead ++];
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (d[v] > d[u] + 1) {
                d[v] = d[u] + 1;
                q[qtail ++] = v;
            }
        }
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N * 3; i ++) {
        scanf("%s", mp[i] + 1);
    }
    init_graph();
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        int x = read_format();
        int y = read_format();
        add_edge(x, y);
    }
    for (int i = 1; i <= V; i ++) {
        bfs(i);
    }
    scanf("%d", &Q);
    for (int i = 1; i <= Q; i ++) {
        int x = read_format();
        int y = read_format();
        int res = dis[x][y];
        res = res < INF32 ? res : -1;
        printf("%d\n", res);
    }
    return 0;
}