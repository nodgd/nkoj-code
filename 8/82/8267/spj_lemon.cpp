#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;

int N, Q;
int ex[MAX_N], ey[MAX_N], a[MAX_N];
int f0[MAX_N], f1[MAX_N];
char op[MAX_N];


int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d", &N, &Q);
    for (int i = 1; i <= Q; i ++) {
        fscanf(fin, "%d%d", &ex[i], &ey[i]);
    }
    fclose(fin);

    for (int i = 1; i <= Q; i ++) {
        fscanf(fans, "%d", &f0[i]);
        if (fscanf(fout, "%d", &f1[i]) != 1) {
            judge_exit(0, "format error line 1");
        }
        if (f0[i] != f1[i]) {
            sprintf(buf, "f[%d]=%d but expect %d\n", i, f1[i], f0[i]);
            judge_exit(0, buf);
        }
    }
    if (fscanf(fout, "%s", op + 1) != 1 || strlen(op + 1) != Q) {
        judge_exit(0, "format error line 2");
    }
    for (int i = 1; i <= N; i ++) a[i] = 1;
    int t = N;
    for (int i = 1; i <= Q; i ++) {
        int x = a[ex[i]] ^ a[ey[i]];
        int y = a[ex[i]] & a[ey[i]];
        if (a[ex[i]] + a[ey[i]] == 0) {
            sprintf(buf, "before op[%d]: a[%d]+a[%d] == 0", i, ex[i], ey[i]);
            judge_exit(0, buf);
        }
        t -= a[ex[i]] && a[ey[i]];
        if (t != f1[i]) {
            sprintf(buf, "after op[%d]: f=%d but should =%d", f1[i], t);
        }
        if (op[i] == '1') swap(x, y);
        a[ex[i]] = x, a[ey[i]] = y;
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "extra output");
    }
    judge_exit(full_score, "accepted");
    return 0;
}