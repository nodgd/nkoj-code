// spj for lemon

#include <bits/stdc++.h>
#include <ext/rope>

using namespace std;
using namespace __gnu_cxx;

const int MAX_N = 200000 + 5;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    fprintf(stderr, "spj_clock=%d\n", clock());
    exit(0);
}

int N, K, c[4];
char sa[MAX_N], sb[MAX_N];
rope<char> A0, A1;

void do_reverse(int p) {
    rope<char> t0 = A0.substr(0, p);
    rope<char> t1 = A1.substr(N - p, p);
    A0.replace(0, p, t1);
    A1.replace(N - p, p, t0);
    // cout << "p=" << p << ", a=" << A0 << endl;
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%s%s", sa + 1, sb + 1);
    N = strlen(sa + 1);
    for (int i = 2; i <= N; i += 2) {
        c[sa[i - 1] - '0' << 1 | sa[i] - '0'] ++;
        c[sb[i - 1] - '0' << 1 | sb[i] - '0'] --;
    }

    if (fscanf(fout, "%d", &K) != 1) {
        judge_exit(0, "K not found");
    }
    if (c[0] || c[3]) {
        if (K != -1) {
            sprintf(buf, "K: expect -1 buf find %d", K);
            judge_exit(0, buf);
        }
    } else {
        if (K < 0 || K > N + 1) {
            sprintf(buf, "K: expect [0,%d] buf find %d", N + 1, K);
            judge_exit(0, buf);
        } 
        A0 = sa + 1;
        reverse(sa + 1, sa + 1 + N);
        A1 = sa + 1;
        for (int i = 1, p; i <= K; i ++) {
            if (fscanf(fout, "%d", &p) != 1) {
                sprintf(buf, "K=%d but p[%d] not found", K, i);
                judge_exit(0, buf);
            }
            if (p < 1 || p > N || (p & 1)) {
                sprintf(buf, "p[%d]=%d unaccepted", i, p);
                judge_exit(0, buf);
            }
            do_reverse(p);
        }
        for (int i = 1; i <= N; i ++) {
            if (A0[i - 1] != sb[i]) {
                sprintf(buf, "final a[%d]=%c but b[%d]=%c", i, A0[i - 1], i, sb[i]);
                judge_exit(0, buf);
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(full_score, "ok");
    return 0;
}