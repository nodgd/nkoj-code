#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 2000 + 5;

int N, Q;
int a[MAX_N][MAX_N], b[MAX_N][MAX_N], c[MAX_N][MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    if (fscanf(fout, "%s\n", buf) != 1 || strcmp(buf, "Yes")) {
        judge_exit(0);
    }
    fscanf(fin, "%d%d", &N, &Q);
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%[^\n]\n", buf) != 1) {
            judge_exit(0);
        }
        int len = strlen(buf);
        for (; len > 0 && buf[len - 1] <= ' '; len --);
        if (len != N * 2 - 1) {
            judge_exit(0);
        }
        for (int j = 1; j <= N; j ++) {
            char t = buf[j - 1 << 1];
            if (t < '0' || t > '2') {
                judge_exit(0);
            }
            a[i][j] = t <= '1' ? t - '0' : -1;
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0);
    }
    for (int i = 0; i <= N; i ++) {
        b[i][0] = b[0][i] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            b[i][j] = b[i - 1][j] * b[i][j - 1] * b[i - 1][j - 1];
            c[i][j] = c[i - 1][j] + c[i][j - 1] - c[i - 1][j - 1];
            if (a[i][j]) {
                b[i][j] *= a[i][j];
            } else {
                c[i][j] ++;
            }
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int l1, r1, l2, r2, val, t;
        fscanf(fin, "%d%d%d%d%d", &l1, &r1, &l2, &r2, &val);
        l1 --, l2 --, val = val <= 1 ? val : -1;
        t = c[r1][r2] - c[l1][r2] - c[r1][l2] + c[l1][l2];
        if (t) {
            t = 0;
        } else {
            t = b[r1][r2] * b[l1][r2] * b[r1][l2] * b[l1][l2];
        }
        if (val != t) {
            judge_exit(0);
        }
    }
    judge_exit(1);
    return 0;
}