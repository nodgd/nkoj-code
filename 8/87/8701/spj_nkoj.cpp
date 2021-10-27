#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

using namespace std;

FILE *fin, *fout, *fans, *frep, *fsco;
int full_score;
char buf[1 << 20];
void judge_exit(int sco, string rep) {
    printf("%d", sco);
    // fprintf(frep, "%s\n", rep.c_str());
    exit(0);
}

const int MAX_N = 100 + 5;
int N, a[MAX_N][MAX_N], ar[MAX_N], ac[MAX_N], K;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    // fans = fopen(argv[3], "r");
    full_score = 1;
    // fsco = fopen(argv[5], "w");
    // frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            fscanf(fin, "%d", &a[i][j]);
        }
    }

    if (fscanf(fout, "%d", &K) != 1 || K < 0 || K > 2e6) {
        judge_exit(0, "Line 1: invalid output");
    }
    for (int k = 1, x, y, d; k <= K; k ++) {
        if (fscanf(fout, "%d %d %s", &x, &y, buf) != 3 ||
            x < 1 || x > N || y < 1 || y > N || strlen(buf) != 1 || buf[0] != '+' && buf[0] != '-') {
            judge_exit(0, "Line " + to_string(k + 1) + ": invalid output");
        }
        d = buf[0] == '+' ? 1 : -1;
        ar[x] += d, ac[y] += d, a[x][y] -= d;
    }
    if (fscanf(fout, "%s", buf) != EOF) {
        judge_exit(0, "Extra output");
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1, b; j <= N; j ++) {
            fscanf(fin, "%d", &b);
            if (a[i][j] + ar[i] + ac[j] != b) {
                sprintf(buf, "Wrong answer at (%d,%d), except b[%d][%d]=%d but found %d after all option.", 
                    i, j, i, j, b, a[i][j] + ar[i] + ac[j]
                );
                judge_exit(0, buf);
            }
        }
    }
    judge_exit(full_score, "ok");
    return 0;
}