#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 200 + 5;
const int MAX_M = 20000 + 5;

int T, N, M;
int edge[MAX_N][MAX_N];
int Op, K, S, ver[MAX_N], vis[MAX_N], pth[MAX_M][2];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                edge[i][j] = 0;
            }
        }
        for (int i = 1; i <= M; i ++) {
            int x, y;
            fscanf(fin, "%d%d", &x, &y);
            edge[x][y] = edge[y][x] = 1;
        }
        
        if (fscanf(fout, "%d", &Op) != 1 || Op < 0 || Op > 2) {
            quitf(0, "read Op failed");
        }
        for (int op = 1; op <= Op; op ++) {
            if (fscanf(fout, "%d%d", &K, &S) != 2 || 
                K < 1 || K > N || S < 0 || S > (N * (N - 1) >> 1) - M) {
                quitf(0, "read K,S failed");
            }
            for (int i = 1; i <= N; i ++) vis[i] = 0;
            for (int i = 1; i <= S; i ++) {
                for (int j = 1; j <= K; j ++) {
                    if (fscanf(fout, "%d", &ver[j]) != 1 ||
                        ver[j] < 1 || ver[j] > N) {
                        quitf(0, "read vertex failed");
                    }
                    if (vis[ver[j]] == i || j > 1 && !edge[ver[j - 1]][ver[j]]) {
                        quitf(0, "not simple path");
                    }
                    vis[ver[j]] = i;
                }
                if (edge[ver[1]][ver[K]]) {
                    quitf(0, "edge already exists before");
                }
                pth[i][0] = ver[1], pth[i][1] = ver[K];
            }
            M += S;
            for (int i = 1; i <= S; i ++) {
                int x = pth[i][0], y = pth[i][1];
                if (edge[x][y]) {
                    quitf(0, "edge already exists now");
                }
                edge[x][y] = edge[y][x] = 1;
            }
        }
        if (M != N * (N - 1) >> 1) {
            quitf(0, "not complete at last");
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}