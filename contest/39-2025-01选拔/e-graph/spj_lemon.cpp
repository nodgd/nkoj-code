#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 500000 + 5;

int N, M;
int ver[MAX_N], vis[MAX_N];
vector<int> e[MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fans, "%s", buf);
    if (fscanf(fout, "%s", buf + 10) != 1) {
        quitf(0, "read failed, line 1");
    }
    if (strcmp(buf, buf + 10)) {
        sprintf(buf + 20, "wrong answer, expect %s", buf);
        quitf(0, buf + 20);
    }
    if (strcmp(buf, "Yes") == 0) {
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &ver[i]) != 1 || 
                ver[i] < 1 || ver[i] > N || vis[ver[i]]) {
                quitf(0, "wrong answer, not permutation");
            }
            vis[ver[i]] = i;
        }
        for (int i = 1; i <= M; i ++) {
            int x, y;
            fscanf(fin, "%d%d", &x, &y);
            if (vis[x] > vis[y]) swap(x, y);
            e[x].push_back(y);
        }
        for (int i = 1; i <= N; i ++) {
            sort(e[i].begin(), e[i].end());
        }
        for (int i = 1; i <= N; i ++) {
            int u = ver[i], x = 0;
            for (int v: e[u]) {
                if (!x || vis[x] > vis[v]) {
                    x = v;
                }
            }
            for (int v: e[u]) {
                if (x != v) {
                    auto it = lower_bound(e[x].begin(), e[x].end(), v);
                    if (it == e[x].end() || *it != v) {
                        sprintf(buf, "wrong answer, (x,y,z)=(%d,%d,%d)", u, x, v);
                        quitf(0, buf);
                    }
                }
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(full_score, "ok");
    return 0;
}