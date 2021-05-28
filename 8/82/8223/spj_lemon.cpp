#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

typedef long long i64;
typedef double f64;

int K, Q, D, M;
int A[1000];
i64 N[10];
char ans[10][1000];

inline bool value_exists(int x) {
    int j = lower_bound(A + 1, A + 1 + D, x) - A;
    return j <= D && A[j] == x;
}
int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d%d%d", &K, &Q, &D, &M);
    for (int i = 1; i <= D; i ++) {
        fscanf(fin, "%d", &A[i]);
    }
    sort(A + 1, A + 1 + D);
    for (int i = 1; i <= Q; i ++) {
        fscanf(fin, "%lld", &N[i]);
        fscanf(fans, "%[^\n]\n", ans[i]);
    }
    fclose(fin), fclose(fans);

    for (int i = 1; i <= Q; i ++) {
        if (fscanf(fout, "%[^\n]\n", buf) != 1) judge_exit(0, "invalid");
        if (strcmp(ans[i], "IMPOSSIBLE") == 0) {
            if (strcmp(buf, "IMPOSSIBLE") != 0) judge_exit(0, "expect IMPOSSIBLE");
        } else {
            if (strcmp(buf, "IMPOSSIBLE") == 0) judge_exit(0, "expect answer");
            int len = strlen(buf);
            i64 n = 0;
            f64 nn = 0;
            for (int p = 0, pp, x; p < len; p = pp + 1) {
                if (sscanf(buf + p, "%d", &x) != 1) judge_exit(0, "invalid");
                if (!value_exists(x)) judge_exit(0, "not exists");
                n = n * K + x;
                nn = nn * K + x;
                if (abs(nn) > 1e24) judge_exit(0, "abs(N) is too large");
                for (pp = p; buf[pp] == '-' || '0' <= buf[pp] && buf[pp] <= '9'; pp ++);
            }
            if (abs(nn) > 1.1e18 || n != N[i]) judge_exit(0, "N is wrong");
        }
    }
    judge_exit(full_score, "ok");
    return 0;
}