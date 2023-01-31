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

const int MAX_N = 200000 + 5;

int T, N;
int fath[MAX_N], son[MAX_N][2];
char color[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        for (int i = 2, p; i <= N; i ++) {
            fscanf(fin, "%d", &p);
            fath[i] = p;
            son[p][son[p][0] > 0] = i;
        }
        
        for (int i = 2; i <= N; i ++) {
            int res, ans;
            ans = i == 4 && fath[3] == fath[4] ? 2 : i & 1;
            if (fscanf(fout, "%d", &res) != 1) {
                quitf(0, "read %%d failed");
            }
            if (res != ans) {
                sprintf(buf, "expect %d but %d found", ans, res);
                quitf(0, buf);
            }
        }
        if (fscanf(fout, "%s", color + 1) != 1 || strlen(color + 1) != N) {
            quitf(0, "read string failed");
        }
        for (int i = 1; i <= N; i ++) {
            if (color[i] != 'w' && color[i] != 'b') {
                quitf(0, "invalid string");
            }
            int ok = 0;
            if (fath[i]) ok |= color[i] != color[fath[i]];
            if (son[i][0]) ok |= color[i] != color[son[i][0]];
            if (son[i][1]) ok |= color[i] != color[son[i][1]];
            if (!ok) {
                quitf(0, "wrong answer");
            }
        }
        
        for (int i = 1; i <= N; i ++) {
            fath[i] = 0;
            son[i][0] = 0;
            son[i][1] = 0;
            color[i] = 0;
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}
