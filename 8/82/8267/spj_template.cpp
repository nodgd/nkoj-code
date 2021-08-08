#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
stringstream fans;
void init_fans();

void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 200000 + 5;

int N, Q;
int ex[MAX_N], ey[MAX_N], a[MAX_N];
int f0[MAX_N], f1[MAX_N];
char op[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    init_fans();

    fscanf(fin, "%d%d", &N, &Q);
    for (int i = 1; i <= Q; i ++) {
        fscanf(fin, "%d%d", &ex[i], &ey[i]);
    }
    fclose(fin);

    for (int i = 1; i <= Q; i ++) {
        fans >> f0[i];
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
    judge_exit(1, "accepted");
    return 0;
}

