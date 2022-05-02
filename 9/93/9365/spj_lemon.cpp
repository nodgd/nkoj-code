#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;

int T, N;
char s[MAX_N];
int a[MAX_N], b[MAX_N], c[MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");
    if (!fin || !fout || !fans) {
        judge_exit(0, "file error");
    }
    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        fscanf(fin, "%s", s + 1);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d%d", &a[i], &b[i]);
        }

        for (int i = 1; i <= N; i ++) {
            fscanf(fans, "%d", &c[i]);
            if (c[i] == -1) break;
        }
        if (c[1] == -1) {
            if (fscanf(fout, "%d", &c[0]) != 1) {
                sprintf(buf, "invalid output on test %d", tid);
                judge_exit(0, buf);
            } else if (c[0] != -1) {
                sprintf(buf, "wrong answer on test %d, expect -1", tid);
                judge_exit(0, buf);
            }
        } else {
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%d", &c[i]) != 1) {
                    sprintf(buf, "invalid output on test %d", tid);
                    judge_exit(0, buf);
                } else if (c[i] != 0 && c[i] != 1) {
                    sprintf(buf, "invalid output on test %d, expect 0/1", tid);
                    judge_exit(0, buf);
                }
                s[c[i] ? a[i] : b[i]] = '.';
            }
            int cnt = 0;
            for (int i = 1; i <= N << 1; i ++) {
                if (s[i] == '(') cnt ++;
                if (s[i] == ')' && -- cnt < 0) break;
            }
            if (cnt) {
                sprintf(buf, "wrong answer on test %d, illegal scheme", tid);
                judge_exit(0, buf);
            }
        }
    }
    sprintf(buf, "all %d test(s) are OK", T);
    judge_exit(full_score, buf);
    return 0;
}