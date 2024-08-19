#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;
const int MAX_M = 10 + 5;

int N, M, K;
int ax[MAX_M], ay[MAX_M];
vector<int> px[MAX_N], py[MAX_N];
int vis[MAX_N], vis_;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d%d", &ax[i], &ay[i]);
    }

    if (fscanf(fout, "%d", &K) != 1 || K != N * M) {
        quitf(0, "wrong answer, K");
    }
    for (int i = 1; i <= K; i ++) {
        int x, y;
        if (fscanf(fout, "%d%d", &x, &y) != 2 ||
            x < 1 || x > N || y < 1 || y > N) {
            quitf(0, "wrong answer, read x,y failed");
        }
        px[x].push_back(y);
        py[y].push_back(x);
        if (px[x].size() > M || py[y].size() > M) {
            quitf(0, "wrong answer, row/column sum!=M");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    for (int i = 1; i <= N; i ++) {
        if (px[i].size() != M) {
            quitf(0, "wrong answer, row/column sum!=M");
        }
        vis_ ++;
        for (int y: px[i]) {
            if (vis[y] == vis_) {
                quitf(0, "wrong answer, (xi,yi)=(xj,yj)");
            }
            vis[y] = vis_;
        }
        if (py[i].size() != M) {
            quitf(0, "wrong answer, row/column sum!=M");
        }
        vis_ ++;
        for (int x: py[i]) {
            if (vis[x] == vis_) {
                quitf(0, "wrong answer, (xi,yi)=(xj,yj)");
            }
            vis[x] = vis_;
        }
    }
    for (int i = 1, ok; i <= M; i ++) {
        ok = 0;
        for (int y: px[ax[i]]) {
            if (y == ay[i]) {
                ok = 1;
                break;
            }
        }
        if (!ok) {
            quitf(0, "wrong answer, some one lost");
        }
        ok = 0;
        for (int x: py[ay[i]]) {
            if (x == ax[i]) {
                ok = 1;
                break;
            }
        }
        if (!ok) {
            quitf(0, "wrong answer, some one lost");
        }
    }
    quitf(1, "ok");
    return 0;
}