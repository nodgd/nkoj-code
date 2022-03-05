#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9137);

const int MAX_N = 50 + 5;

int T, tid, N, M;
char a[MAX_N][MAX_N];

void gen_write() {
    // printf("[tid=%d]", tid);
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (a[i][j] == '-' || a[i][j] == '|') {
                a[i][j] = Rand() & 2 ? '-' : '|';
            }
        }
        a[i][M + 1] = 0;
        printf("%s\n", a[i] + 1);
    }
    // printf("\n");
    fflush(stdout);
}
void gen_rotate() {
    static char b[MAX_N][MAX_N];
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            b[j][i] = a[i][j];
        }
    }
    swap(N, M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = b[i][j];
        }
    }
}

// 地图全是同一个东西
void gen1(int N_, int M_, char ch) {
    N = N_, M = M_;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = ch;
        }
    }
    gen_write();
}
// 边界反光
void gen2(bool rotate) {
    N = M = 50;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
        }
    }
    for (int i = 1; i <= M; i ++) {
        a[1][i] = i & 1 ? '/' : '\\';
        a[N][i] = i & 1 ? '\\' : '/';
    }
    for (int i = 1; i <= M; i += 2) {
        int x, y;
        x = Rand() % (N - 2) + 2;
        y = i + Rand() % 2;
        a[x][y] = Rand() & 1 ? '-' : '|';
        
        if (Rand() % 3) {
            do {
                x = Rand() % (N - 2) + 2;
                y = i + Rand() % 2;
            } while (a[x][y] != '.');
            a[x][y] = '#';
        } else {
            int x = Rand() & 1 ? 1 : N;
            a[x][i] = a[x][i + 1] = '.';
        }
    }
    if (rotate) gen_rotate();
    gen_write();
}
const int dx[4] = {0, -1, 0, 1}, dy[4] = {1, 0, -1, 0};
bool simu(int x, int y, int d, vector<int> &pos) {
    // fprintf(stderr, "simu: x=%d,y=%d,d=%d   a[x][y]=%c\n", x, y, d, a[x][y]);
    for (; x >= 1 && x <= N && y >= 1 && y <= M; ) {
        x += dx[d], y += dy[d];
        if (x < 1 || x > N || y < 1 || y > M || a[x][y] == '#') break;
        if (a[x][y] == '.') pos.push_back(x << 8 | y);
        if (a[x][y] == '\\') d = d ^ 3;
        if (a[x][y] == '/') d = d ^ 1;
        if (a[x][y] == '-' || a[x][y] == '|') return 0;
    }
    return 1;
}
int simu_denger(int x, int y, int d) {
    for (; x >= 1 && x <= N && y >= 1 && y <= M; ) {
        x += dx[d], y += dy[d];
        if (x < 1 || x > N || y < 1 || y > M || a[x][y] == '#') return 0;
        if (a[x][y] == '\\') d = d ^ 3;
        if (a[x][y] == '/') d = d ^ 1;
        if (a[x][y] == '-' || a[x][y] == '|') return x << 8 | y;
    }
    return 0;
}
// 上下边界光源，中间每列1个镜子
void gen3(bool rotate) {
    static int vis[MAX_N][MAX_N];
    N = M = 50;
    // fprintf(stderr, "tid=%d, N=%d,M=%d\n", tid, N, M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
            vis[i][j] = 0;
        }
    }
    for (int y = 1; y <= M; y ++) {
        int x = Rand() % (N - 2) + 2;
        a[x][y] = Rand() & 1 ? '/' : '\\';
    }
    // fprintf(stderr, "tid=%d,  N=%d,M=%d\n", tid, N, M);
    // for (int i = 1; i <= N; i ++) {
    //     for (int j = 1; j <= M; j ++) {
    //         fprintf(stderr, "%c", a[i][j]);
    //     }
    //     fprintf(stderr, "\n");
    // }
    // fprintf(stderr, "\n\n");
    for (int x = 1, y = 1; y <= M; y ++) {
        if (a[x][y] != '.' || vis[x][y]) continue;
        vector<int> pos;
        simu(x, y, 3, pos);
        int xx = 0, yy = 0;
        if (pos.size()) xx = pos.back() >> 8, yy = pos.back() & 255;
        if (xx == 1 || xx == N) {
            (Rand() & 1 ? a[x][y] : a[xx][yy]) = '|'; 
        } else {
            a[x][y] = '|';
        }
        vis[x][y] = 1;
        for (int p: pos) vis[p >> 8][p & 255] = 1;
    }
    for (int x = N, y = 1; y <= M; y ++) {
        if (a[x][y] != '.' || vis[x][y]) continue;
        vector<int> pos;
        simu(x, y, 1, pos);
        int xx = 0, yy = 0;
        if (pos.size()) xx = pos.back() >> 8, yy = pos.back() & 255;
        if (xx == 1 || xx == N) {
            (Rand() & 1 ? a[x][y] : a[xx][yy]) = '|'; 
        } else {
            a[x][y] = '|';
        }
        vis[x][y] = 1;
        for (int p: pos) vis[p >> 8][p & 255] = 1;
    }
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            if (a[x][y] == '.' && !vis[x][y]) {
                fprintf(stderr, "x=%d, y=%d, vis error\n", x, y);
                exit(0);
            }
        }
    }
    if (rotate) gen_rotate();
    gen_write();
}
// 每行一个镜片
void gen4(bool rotate) {
    N = Rand() % 50 + 1;
    M = Rand() % 50 + 1;
    if (N < M) swap(N, M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
        }
    }
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
        if (i > M) p[i] = Rand() % M + 1;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        if (!p[i]) continue;
        a[i][p[i]] = Rand() % 2 ? '-' : '|';
    }
    if (rotate) gen_rotate();
    gen_write();
}
// 有障碍，无镜片，适当添加光源，再填坑
void gen5(bool rotate) {
    N = M = 50;
    if (Rand() % 5 == 0) {
        N = 50 - Rand() % 20;
        M = 50 - Rand() % 20;
    }
    static int vis[MAX_N][MAX_N];
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
            vis[i][j] = 0;
        }
    }
    int n = Rand() % min(N, M) + 1;
    for (int i = 1; i <= n; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % M + 1;
        } while (a[x][y] != '.');
        a[x][y] = '#';
        int d = Rand() % 4, k = 1;
        for (; Rand() % 5; k ++);
        for (; k --; d ^= Rand() & 1 ? 1 : 3) {
            int s = d == 0 ? M - y :
                    d == 1 ? x - 1 :
                    d == 2 ? y - 1 :
                    d == 3 ? N - x : 0;
            for (s = Rand() % (s + 1); s --; ) {
                x += dx[d], y += dy[d];
                a[x][y] = '#';
            }
        }
    }

    // fprintf(stderr, "tid=%d,  N=%d,M=%d\n", tid, N, M);
    // for (int i = 1; i <= N; i ++) {
    //     for (int j = 1; j <= M; j ++) {
    //         fprintf(stderr, "%c", a[i][j]);
    //     }
    //     fprintf(stderr, "\n");
    // }
    // fprintf(stderr, "\n\n");

    vector<int> pos;
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            if (a[x][y] == '.') pos.push_back(x << 8 | y);
        }
    }
    shuffle(pos.begin(), pos.end(), Rand);
    for (int p: pos) {
        int x = p >> 8, y = p & 255;
        if (vis[x][y]) continue;
        int b = 15;

        a[x][y] = '-';
        if (simu_denger(x, y, 0)) b ^= 1;
        if (simu_denger(x, y, 1)) b ^= 2;
        if (simu_denger(x, y, 2)) b ^= 4;
        if (simu_denger(x, y, 3)) b ^= 8;
        
        string as = "#";
        if ((b & 1) && (b & 4)) as += "--------";
        if ((b & 2) && (b & 8)) as += "||||||||";
        a[x][y] = as[Rand() % (int)as.size()];

        vector<int> loc;
        if (a[x][y] == '-') {
            simu(x, y, 0, loc);
            simu(x, y, 2, loc);
        } else if (a[x][y] == '|') {
            simu(x, y, 1, loc);
            simu(x, y, 3, loc);
        }
        for (int l: loc) vis[l >> 8][l & 255] = 1;
    }
    if (rotate) gen_rotate();
    gen_write();
}
// 先放墙壁和镜片，在尽量覆盖
void gen6(bool rotate) {
    N = M = 50;
    if (Rand() % 5 == 0) {
        N = 50 - Rand() % 20;
        M = 50 - Rand() % 20;
    }
    static char vis[MAX_N][MAX_N];
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
            vis[i][j] = 0;
        }
    }
    int n = Rand() % (N * M / 2) + 1;
    for (int i = 1; i <= n; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % M + 1;
        } while (a[x][y] != '.');
        a[x][y] = "#////\\\\\\\\"[Rand() % 9];
    }
    
    // fprintf(stderr, "tid=%d,  N=%d,M=%d\n", tid, N, M);
    // for (int i = 1; i <= N; i ++) {
    //     for (int j = 1; j <= M; j ++) {
    //         fprintf(stderr, "%c", a[i][j]);
    //     }
    //     fprintf(stderr, "\n");
    // }
    // fprintf(stderr, "\n\n");

    vector<int> pos;
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            if (a[x][y] == '.') pos.push_back(x << 8 | y);
        }
    }
    shuffle(pos.begin(), pos.end(), Rand);
    for (int p: pos) {
        int x = p >> 8, y = p & 255;
        if (vis[x][y]) continue;
        int b = 15;

        a[x][y] = '-';
        if (simu_denger(x, y, 0)) b ^= 1;
        if (simu_denger(x, y, 1)) b ^= 2;
        if (simu_denger(x, y, 2)) b ^= 4;
        if (simu_denger(x, y, 3)) b ^= 8;
        
        string as = "#/\\";
        if ((b & 1) && (b & 4)) as += "------------";
        if ((b & 2) && (b & 8)) as += "||||||||||||";
        a[x][y] = as[Rand() % (int)as.size()];

        vector<int> loc;
        if (a[x][y] == '-') {
            simu(x, y, 0, loc);
            simu(x, y, 2, loc);
        } else if (a[x][y] == '|') {
            simu(x, y, 1, loc);
            simu(x, y, 3, loc);
        }
        for (int l: loc) vis[l >> 8][l & 255] = 1;
    }
    if (rotate) gen_rotate();
    gen_write();
}

//极限有解
void gen7(bool rotate) {
    N = 50, M = 50;
    for (int i = 1; i <= N; i ++) {
        int t = Rand() & 1;
        for (int j = 1; j <= M; j ++) {
            a[i][j] = Rand() % 2 == t ? '-' : '#';
            if ((i == 1 || i == N) && a[i][j] == '#' && Rand() % 5) {
                a[i][j] = "/\\"[Rand() & 1];
            }
        }
    }
    if (rotate) gen_rotate();
    gen_write();
}

int main() {
    freopen("1.in", "w", stdout);
    T = 200;
    printf("%d\n", T);
    for (tid = 0; tid < T; tid ++) {
        if (tid < 24) {
            int n = tid % 4 < 2 ? 1 : 50;
            int m = tid % 2 < 1 ? 1 : 50;
            char c = ".|-#/\\"[tid / 4];
            gen1(n, m, c);
        } else if (tid < 30) {
            gen7(tid & 1);
        } else if (tid < 40) {
            gen2(tid & 1);
        } else if (tid < 60) {
            gen3(tid & 1);
        } else if (tid < 80) {
            gen4(tid & 1);
        } else if (tid < 100) {
            gen5(tid & 1);
        } else {
            gen6(tid & 1);
        }
    }
    return 0;
}