#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int T, N;
int d[MAX_N], p[MAX_N], c[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        for (int i = 1; i < N; i ++) {
            int x, y;
            fscanf(fin, "%d%d", &x, &y);
            d[x] ++, d[y] ++;
        }
        int ans = 0;
        for (int i = 1; i <= N; i ++) {
            ans += d[i] == 1;
        }
        ans = ans >= N - ans;

        if (!ans) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "No")) {
                quitf(0, "wrong answer, expect 'No'");
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
                quitf(0, "wrong answer, expect 'Yes'");
            }
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%d", &p[i]) != 1 || 
                    p[i] < 1 || p[i] > N || c[p[i]]) {
                    quitf(0, "wrong answer, expect permutation");
                }
                c[p[i]] = 1;
                if (d[i] > 1 && d[p[i]] > 1) {
                    quitf(0, "wrong answer, bad scheme");
                }
            }
        }

        for (int i = 1; i <= N; i ++) {
            d[i] = 0, p[i] = 0, c[i] = 0;
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}