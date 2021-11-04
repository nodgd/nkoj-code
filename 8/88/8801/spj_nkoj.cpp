#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 2500 + 5;
int N, M;
char a[MAX_N][MAX_N], op[10];
int fath[MAX_N << 1], cnt[MAX_N << 1][2], Ans;
int K, x, y;

int getfath(int i) {
    return fath[i] == i ? i : fath[i] = getfath(fath[i]);
}

int main() {
    fin = fopen("input.txt", "r");
    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= N + M; i ++)  {
        fath[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%s", a[i] + 1);
        for (int j = 1; j <= M; j ++) {
            if (a[i][j] == 'R') {
                fath[getfath(N + j)] = getfath(i);
            }
        }
    }
    for (int i = 1; i <= N + M; i ++) {
        cnt[getfath(i)][i > N] ++;
    }
    int n = 0, m = 0, t = 0;
    for (int i = 1; i <= N + M; i ++) {
        if (fath[i] != i) continue;
        if (!cnt[i][1]) n ++;
        else if (!cnt[i][0]) m ++;
        else t ++;
    }
    (n < m ? m : n) += t;
    Ans = N * M - n * m;

    fout = fopen("output.txt", "r");
    if (fscanf(fout, "%d", &K) != 1 ||
        K < 0 || K > N + M) {
        judge_exit(0, "invalid");
    }
    for (int i = 1; i <= K; i ++) {
        if (fscanf(fout, "%s%d%d", op, &x, &y) != 3 ||
            strlen(op) != 1 || op[0] != 'X' && op[0] != 'Y' ||
            x < 1 || x > N || y < 1 || y > M || a[x][y] != 'R') {
            judge_exit(0, "invalid");
        }
        if (op[0] == 'X') {
            for (y = 1; y <= M; y ++) a[x][y] = 'W';
        } else {
            for (x = 1; x <= N; x ++) a[x][y] = 'W';
        }
    }
    int cnt = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            cnt += a[i][j] == 'W';
        }
    }
    if (cnt != Ans) {
        judge_exit(0, "wrong answer");
    }
    judge_exit(1, "accepted");
    return 0;
}