#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.16lf\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 48 + 5;
const int MAX_L = 60 + 5;

int N, L;
struct Decision {
    int c, p;
} f[MAX_N][MAX_N][MAX_L];
i64 m[MAX_N];
int q[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    int MAX_L = N <= 4 ? 16 : N <= 32 ? 60 : 9;
    if (fscanf(fout, "%d", &L) != 1 || L < 0 || L > MAX_L) {
        quitf(0, "invalid output, read L");
    }
    for (int s = 1, s_; s <= N; s ++) {
        if (fscanf(fout, "%d", &s_) != 1 || s_ != s) {
            quitf(0, "invalid output, read s");
        }
        for (int i = 1; i <= N; i ++) {
            for (int l = 1, p; l <= L; l ++) {
                if (fscanf(fout, "%s%d", buf, &p) != 2 || 
                    strlen(buf) != 1 || buf[0] != 'T' && buf[0] != 'F' ||
                    p < 1 || p > N) {
                    quitf(0, "invalid output, read c,t");
                }
                f[s][i][l].c = buf[0] == 'T';
                f[s][i][l].p = p;
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    auto cmp_by_m = [] (int i, int j) {
        return m[i] < m[j] || m[i] == m[j] && i < j;
    };
    for (int i = 1; i <= N; i ++) {
        for (int s = 1; s <= N; s ++) {
            m[s] = i == s, q[s] = s;
        }
        for (int l = 1; l <= L; l ++) {
            sort(q + 1, q + 1 + N, cmp_by_m);
            for (int j = 1; j < N; j ++) {
                int s = q[j], t = q[j + 1];
                if (m[s] == m[t]) {
                    if (f[s][i][l].c != f[t][i][l].c || f[s][i][l].p != f[t][i][l].p) {
                        sprintf(buf, "wrong answer[1], player=%d,round=%d,start1=%d,start2=%d", i, l, s, t);
                        quitf(0, buf);
                    }
                    if (l == L) {
                        sprintf(buf, "wrong answer[2], player=%d,start1=%d,start2=%d\n", i, s, t);
                    }
                }
            }
            for (int s = 1; s <= N; s ++) {
                m[s] |= (i64)f[s][f[s][i][l].p][l].c << l;
            }
        }
    }

    double sco = 0;
    if (N == 3 || N == 4) {
        if (L <= 2) sco = 16;
        else if (L <= 4) sco = 16 - 7 * (L - 2);
        sco /= 16;
    } else if (N == 32) {
        if (L <= 8) sco = 60;
        else if (L <= 27) sco = 60 - 3 * (L - 8);
        sco /= 60;
    } else {
        if (L <= 9) sco = 24;
        sco /= 24;
    }
    quitf(sco, "ok");
    return 0;
}