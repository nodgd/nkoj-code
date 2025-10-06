#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

int N, W, Ans, ans, c[25];
int f[35][1005];

void check(int x, int xc, int y, int yc) {
    int mx = 0, la = 0;
    for (int i = 0; i < W; i ++) {
        if (f[i][x] == xc && f[i][y] == yc) {
            mx = mx < i - la ? i - la : mx;
            la = i;
        }
    }
    mx = mx < W - la ? W - la : mx;
    ans = ans < mx ? mx : ans;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    int N, W, Ans, ans;
    fscanf(fin, "%d%d", &N, &W);
    c[0] = 1;
    for (int i = 1; ; i ++) {
        if (c[i / 2 - 1] >= N) {
            Ans = i;
            break;
        }
        for (int j = i; j >= 1; j --) {
            c[j] += c[j - 1];
        }
    }

    for (int i = 0; i < W; i ++) {
        if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != N) {
            quitf(0, "read line failed");
        }
        for (int j = 0; j < N; j ++) {
            if (buf[j] < '0' || buf[j] > '1') {
                quitf(0, "not 01 string");
            }
            f[i][j] = buf[j] - '0';
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    for (int i = 0; i < N; i ++) {
        for (int j = i + 1; j < N; j ++) {
            check(i, 0, j, 0);
            check(i, 0, j, 1);
            check(i, 1, j, 0);
            check(i, 1, j, 1);
        }
    }
    if (ans <= Ans) quitf(1, "ans=Ans");
    if (ans == Ans + 1) quitf(0.5, "ans=Ans+1");
    if (ans == Ans + 2) quitf(0.2, "ans=Ans+2");
    quitf(0, "wrong answer");
    return 0;
}