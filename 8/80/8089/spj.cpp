// spj for lemon

#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    fprintf(stderr, "spj_clock=%d\n", clock());
    exit(0);
}

typedef pair<int,int> p32;

int N, M, K;
map<p32, int> E;

int fath[MAX_N], siz[MAX_N];
vector<int> ver[MAX_N][5];

int get_fath(int i) {
    return i == fath[i] ? i : fath[i] = get_fath(fath[i]);
}
void op_join(int x, int y) {
    x = get_fath(x), y = get_fath(y);
    if (siz[x] < siz[y]) swap(x, y);
    fath[y] = x, siz[x] += siz[y];
    for (int a = 1; a <= 4; a ++) {
        ver[x][a].insert(ver[x][a].end(), ver[y][a].begin(), ver[y][a].end());
        vector<int>().swap(ver[y][a]);
    }
}
void op_repaint(int x, int a, int b) {
    x = get_fath(x);
    if (ver[x][a].size() > ver[x][b].size()) {
        ver[x][a].swap(ver[x][b]);
    }
    ver[x][b].insert(ver[x][b].end(), ver[x][a].begin(), ver[x][a].end());
    vector<int>().swap(ver[x][a]);
}
void op_connect(int I, int x, int a, int b) {
    x = get_fath(x);
    for (int u: ver[x][a]) {
        for (int v: ver[x][b]) {
            p32 e = make_pair(u, v);
            if (!E.count(e)) {
                sprintf(buf, "step %d: edge (%d,%d) is not in original graph", I, u, v);
                judge_exit(0, buf);
            }
            if (E[e]) {
                sprintf(buf, "step %d: edge (%d,%d) is repeated", I, u, v);
                judge_exit(0, buf);
            }
            M --;
            E[e] = 1;
            E[make_pair(v, u)] = 1;
        }
    }
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1, x, y; i <= M; i ++) {
        fscanf(fin, "%d%d", &x, &y);
        E[make_pair(x, y)] = 0;
        E[make_pair(y, x)] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        ver[i][1].push_back(i);
    }
    fclose(fin);

    if (fscanf(fout, "%d", &K) != 1) {
        judge_exit(0, "K not found");
    }
    if (K < 0 || K > 1e6) {
        sprintf(buf, "K=%d unaccepted", K);
        judge_exit(0, buf);
    }
    for (int i = 1, x, y, a, b; i <= K; i ++) {
        if (fscanf(fout, "%s", buf) != 1) {
            sprintf(buf, "step %d: format error", i);
            judge_exit(0, buf);
        }
        if (buf[0] == 'j' && buf[1] == 0) {
            if (fscanf(fout, "%d%d", &x, &y) != 2) {
                sprintf(buf, "step %d: format error", i);
                judge_exit(0, buf);
            }
            if (x < 1 || x > N || y < 1 || y > N) {
                sprintf(buf, "step %d: N=%d but x=%d,y=%d", i, N, x, y);
                judge_exit(0, buf);
            }
            op_join(x, y);
        } else if (buf[0] == 'r' && buf[1] == 0) {
            if (fscanf(fout, "%d%d%d", &x, &a, &b) != 3) {
                sprintf(buf, "step %d: format error", i);
                judge_exit(0, buf);
            }
            if (x < 1 || x > N) {
                sprintf(buf, "step %d: N=%d but x=%d", i, N, x);
                judge_exit(0, buf);
            }
            if (a < 1 || a > 4 || b < 1 || b > 4 || a == b) {
                sprintf(buf, "step %d: a=%d,b=%d unaccepted", i, a, b);
                judge_exit(0, buf);
            }
            op_repaint(x, a, b);
        } else if (buf[0] == 'c' && buf[1] == 0) {
            if (fscanf(fout, "%d%d%d", &x, &a, &b) != 3) {
                sprintf(buf, "step %d: format error", i);
                judge_exit(0, buf);
            }
            if (x < 1 || x > N) {
                sprintf(buf, "step %d: N=%d but x=%d", i, N, x);
                judge_exit(0, buf);
            }
            if (a < 1 || a > 4 || b < 1 || b > 4 || a == b) {
                sprintf(buf, "step %d: a=%d,b=%d unaccepted", i, a, b);
                judge_exit(0, buf);
            }
            op_connect(i, x, a, b);
        } else {
            sprintf(buf, "step %d: format error", i);
            judge_exit(0, buf);
        }
    }
    if (M) {
        sprintf(buf, "finally, %d edge(s) not generated", M);
        judge_exit(0, buf);
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "extra output");
    }
    judge_exit(full_score, "ok");
    return 0;
}