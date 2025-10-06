#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

const int MAX_N = 4000 + 5;

FILE *fin, *fout, *fsco, *frep;
int T, N, K;
char a[MAX_N], b[MAX_N], buf[MAX_N];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

int main() {
    fin = fopen("datax.in", "r");
    fout = fopen("my-1.out", "r");
    fsco = frep = stdout;

    fscanf(fin, "%d", &T);
    for (int t = 1; t <= T; t ++) {
        fscanf(fin, "%s%s", a + 1, b + 1);
        N = strlen(a + 1);
        if (fscanf(fout, "%d", &K) != 1) {
            sprintf(buf, "t=%d: expect K but find EOF", t);
            judge_exit(0, buf);
        }
        if (K < -1 || K > N + 1) {
            sprintf(buf, "t=%d: N=%d but find K=%d\n", t, N, K);
            judge_exit(0, buf);
        }
        // fprintf(stderr, "t=%d: N=%d, K=%d\n", t, N, K);
        int a0 = 0, a1 = 0, b0 = 0, b1 = 0;
        for (int i = 1; i <= N; i += 2) {
            a0 += a[i] == '0' && a[i + 1] == '0';
            a1 += a[i] == '1' && a[i + 1] == '1';
            b0 += b[i] == '0' && b[i + 1] == '0';
            b1 += b[i] == '1' && b[i + 1] == '1';
        }
        if (a0 != b0 || a1 != b1) {
            if (K != -1) {
                sprintf(buf, "t=%d: expect K=-1 but find %d", t, K);
                judge_exit(0, buf);
            } 
        }else {
            for (int i = 1, p; i <= K; i ++) {
                if (fscanf(fout, "%d", &p) != 1 || p < 1 || p > N || (p & 1)) {
                    sprintf(buf, "t=%d: expect even number in [2, N] but find %d", t, p);
                    judge_exit(0, buf);
                }
                reverse(a + 1, a + p + 1);
            }
            if (strcmp(a + 1, b + 1)){
                sprintf(buf, "t=%d: wrong answer\na=%s\nb=%s\n", t, a + 1, b + 1);
                judge_exit(0, buf);
            }
        }
        memset(a, 0, sizeof(char) * (N + 1));
        memset(b, 0, sizeof(char) * (N + 1));
    }
    judge_exit(1, "ok");
    return 0;
}