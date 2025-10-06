#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout, *fsave;
#ifdef LOCAL
const char* SAVE = "nodgd_akioi_P12519_CEOI2025_D2T3.txt";
#else
const char* SAVE = "C:/Website/TouchStone/App_Data/Judge/nodgd_akioi_P12519_CEOI2025_D2T3.txt";
#endif
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    if (sco != 1) {
        fclose(fsave);
        fsave = fopen(SAVE, "w");
        fprintf(fsave, "error");
    }
    printf("%d\n", sco);
#ifdef LOCAL
    printf("%s\n", rep);
#endif
    exit(0);
}

const int MAX_T = 100 + 5;
const int MAX_N = 10000 + 5;
const int MAX_M = 50000 + 5;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    fsave = fopen(SAVE, "w");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    int T, n, m, t;
    fscanf(fin, "%*s%d", &T);
    fprintf(fsave, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d%d", &n, &m, &t);
        if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != m) {
            quitf(0, "invalid outout, read string failed");
        }
        for (int i = 0; i < m; i ++) {
            if (buf[i] < '0' || buf[i] > '1') {
                quitf(0, "invalid output, read 01 string failed");
            }
        }
        fprintf(fsave, "%d %d %d\n", n, m, t);
        for (int i = 0; i < m; i ++) {
            int x, y;
            fscanf(fin, "%d%d", &x, &y);
            fprintf(fsave, "%d %d %c\n", x, y, buf[i]);
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}