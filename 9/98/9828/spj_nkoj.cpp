const char Ans[][4] = {
////////
};

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[128 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 500000 + 5;

int T, N, M;
struct Edge {
    int x, y, z, l, r;
} e[MAX_N];
int ei[MAX_N], fath[MAX_N];

bool read_yes_no() {
    if (fscanf(fout, "%s", buf) != 1) {
        return 0;
    }
    int len = strlen(buf);
    if (len < 2 || len > 3) {
        return 0;
    }
    for (int i = 0; i < len; i ++) {
        if ('a' <= buf[i] && buf[i] <= 'z') {
            buf[i] -= 32;
        }
    }
    return !strcmp(buf, "YES") || !strcmp(buf, "NO");
}
int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
void judge_one(int tid) {
    if (!read_yes_no()) {
        sprintf(buf, "Case %d: read YES/NO failed", tid);
        judge_exit(0, buf);
    }
    if (strcmp(Ans[tid - 1], buf)) {
        sprintf(buf, "Case %d: expect '%s' but find '%s'", tid, Ans[tid - 1], buf);
        judge_exit(0, buf);
    }
    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d%d%d%d", &e[i].x, &e[i].y, &e[i].l, &e[i].r);
    }
    if (!strcmp(buf, "NO")) {
        return;
    }

    for (int i = 1; i <= M; i++) {
        ei[i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        if (fscanf(fout, "%d", &e[i].z) != 1) {
            sprintf(buf, "Case %d: read w[%d] failed", tid, i);
            judge_exit(0, buf);
        }
        if (e[i].z < e[i].l || e[i].r < e[i].z || ei[e[i].z]) {
            sprintf(buf, "Case %d: invalid w[%d]=%d", tid, i, e[i].z);
            judge_exit(0, buf);
        }
        ei[e[i].z] = i;
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    sprintf(buf, "Case %d: wrong answer", tid);
    for (int ii = 1; ii <= M; ii ++) {
        int i = ei[ii];
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (i < N ^ x != y) {
            judge_exit(0, buf);
        }
        fath[x] = y;
    }
}
int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        judge_one(tid);
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}