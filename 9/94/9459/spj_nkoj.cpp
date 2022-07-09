#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(double sco, const char* rep) {
    printf("%.10lf\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 5000 + 5;
const i64 INF64 = 2e18;

int T, N, Nmax;
int a[MAX_N], vis[MAX_N];
i64 K, F, f[MAX_N], s[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%lld", &K);
        if (fscanf(fout, "%d", &N) != 1 || N <= 0 || N > 5000) {
            sprintf(buf, "Case %d: N error", tid);
            judge_exit(0, buf);
        }
        Nmax = Nmax < N ? N : Nmax;
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 0 || a[i] >= N || vis[a[i]] == tid) {
                sprintf(buf, "Case %d: a[i] error", tid);
                judge_exit(0, buf);
            }
            vis[a[i]] = tid;
            a[i] ++;
        }
        for (int i = 1; i <= N; i ++) {
            s[i] = 0;
        }
        F = 1;
        for (int i = 1; i <= N; i ++) {
            f[i] = 1;
            for (int j = a[i] - 1; j >= 1; j -= j & -j) {
                f[i] += s[j];
            }
            F += f[i];
            if (F > K) {
                break;
            }
            for (int j = a[i]; j <= N; j += j & -j) {
                s[j] += f[i];
            }
        }
        if (F != K) {
            sprintf(buf, "Case %d: wrong answer", tid);
            judge_exit(0, buf);
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }


    double sco = 0;
    if (Nmax <= 90) {
        sco = 90.0;
    } else if (Nmax <= 120) {
        sco = 90.0 - (Nmax - 90.0) / 3.0;
    } else if (Nmax <= 5000) {
        sco = 80.0 - (Nmax - 120.0) / 65.0;
    } else {
        sco = 0;
    }
    judge_exit(sco / 90.0, "ok");
    return 0;
}