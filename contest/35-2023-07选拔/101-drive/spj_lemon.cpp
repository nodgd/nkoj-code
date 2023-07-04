#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int T, N;
int g[MAX_N][3], f[MAX_N][3], ff[MAX_N][3];
int cnt[MAX_N][3], vis[MAX_N][3], vis_, dis[MAX_N][3];

bool solve() {
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            if (f[i][j] % 3) {
                return false;
            } else {
                cnt[f[i][j] / 3][j] ++;
            }
        }
    }
    if (cnt[0][0] == N || cnt[0][1] == N || cnt[0][2] == N) {
        return false;
    }
    for (int i = 1; i <= N; i ++) {
        if (cnt[i][0] != cnt[i][1] || cnt[i][1] != cnt[i][2] || cnt[i][0] % i) {
            return false;
        }
    }
    return true;
}

void go(int i, int j, int d) {
    if (!vis[i][j]) {
        vis[i][j] = vis_;
        dis[i][j] = d;
        go(g[i][j], j < 2 ? j + 1 : 0, d + 1);
    } else if (vis[i][j] == vis_) {
        int t = d - dis[i][j], ii = i, jj = j;
        do {
            ff[ii][jj] = t;
            ii = g[ii][jj];
            jj = jj < 2 ? jj + 1 : 0;
        } while (ii != i || jj != j);
    }
}
bool check() {
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            if (!vis[i][j]) {
                vis_ ++, go(i, j, 0);
            }
            if (ff[i][j] != f[i][j]) {
                return false;
            }
        }
    }
    return true;
}

void clear() {
    for (int i = 0; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            cnt[i][j] = 0;
            vis[i][j] = 0;
            dis[i][j] = 0;
            ff[i][j] = 0;
        }
    }
    vis_ = 0;
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d%d%d", &f[i][0], &f[i][1], &f[i][2]);
        }
        if (!solve()) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "No")) {
                sprintf(buf, "tid=%d, wrong answer, expect 'No'", tid);
                quitf(0, buf);
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
                sprintf(buf, "tid=%d, wrong anwer, expect 'Yes'", tid);
                quitf(0, buf);
            }
            for (int i = 1; i <= N; i ++) {
                for (int j = 0; j < 3; j ++) {
                    if (fscanf(fout, "%d", &g[i][j]) != 1||
                        g[i][j] < 1 || g[i][j] > N) {
                        sprintf(buf, "tid=%d,i=%d, invalid output, a[i],b[i],c[i]", tid, i);
                        quitf(0, buf);
                    }
                }
            }
            if (!check()) {
                sprintf(buf, "tid=%d, wrong answer, scheme", tid);
                quitf(0, buf);
            }
        }
        clear();
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(full_score, "ok");
    return 0;
}