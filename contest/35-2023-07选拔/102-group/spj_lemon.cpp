#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <bitset>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 1000 + 5;
const int MAX_M = 5000 + 5;

int N, M;
int ex[MAX_M], ey[MAX_M], fath[MAX_N];
bitset<MAX_N> gr[MAX_M];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d%d", &ex[i], &ey[i]);
    }
    fclose(fin);

    for (int k = 1; k <= M; k ++) {
        if (fscanf(fout, "%s", buf + 1) != 1) {
            quitf(0, "read line failed");
        }
        if (strlen(buf + 1) != N) {
            quitf(0, "line invalid: line length");
        }
        bitset<MAX_N> g[2];
        int u[2] = {};
        for (int i = 1; i <= N; i ++) {
            if (buf[i] < '0' || buf[i] > '1') {
                quitf(0, "line invalid: not 01");
            }
            u[buf[i] - '0'] = i;
            g[buf[i] - '0'].set(i);
        }
        if (!u[0] || !u[1]) {
            quitf(0, "line invalid: all vertex in one group");
        }
        for (int i = 1; i < k; i ++) {
            if (g[0] == gr[i] || g[1] == gr[i]) {
                quitf(0, "wrong answer: duplicated");
            }
        }
        gr[k] = g[1];

        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
        }
        for (int i = 1; i <= M; i ++) {
            if (buf[ex[i]] == buf[ey[i]]) {
                fath[get_fath(ex[i])] = get_fath(ey[i]);
            }
        }
        u[0] = get_fath(u[0]);
        u[1] = get_fath(u[1]);
        if (u[0] == u[1]) {
            quitf(0, "judge error: u[0]==u[1]");
        }
        for (int i = 1; i <= N; i ++) {
            if (get_fath(i) != u[buf[i] - '0']) {
                quitf(0, "wrong answer: not connected");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(full_score, "ok");
    return 0;
}