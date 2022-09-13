#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int N, M, S, M_, S_;
int state[MAX_N], last_pos[MAX_N], from_rot[MAX_N], rot;

int main(int argc, char* argv[]) {
    assert(argc >= 7);
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    // fans = fopen("argv[3]", "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d%d", &N, &M_, &S_);
    for (int i = 0, x; i < N; i ++) {
        fscanf(fin, "%d", &x);
        last_pos[x] = i, state[x] = 0;
    }
    fclose(fin);

    if (fscanf(fout, "%d", &M) != 1) {
        judge_exit(0, "read m failed");
    } else if (M < 0 || M > M_) {
        judge_exit(0, "m out of limits");
    }
    for (int i = 1; i <= M; i ++) {
        int op, k, x, t;
        if (fscanf(fout, "%d", &op) != 1 || op < 1 || op > 3) {
            judge_exit(0, "read op failed");
        }
        if (op == 1) {
            if (fscanf(fout, "%d", &k) != 1 || k < 1 || k > N) {
                judge_exit(0, "op=1, read k failed");
            }
            if ((S += k) > S_) {
                judge_exit(0, "s out of limits");
            }
            for (int j = 1; j <= k; j ++) {
                if (fscanf(fout, "%d", &x) != 1 || x < 0 || x > N || state[x]) {
                    judge_exit(0, "op=1, read x failed");
                }
                state[x] = 1;
                from_rot[x] = rot;
            }
        } else if (op == 2) {
            if (fscanf(fout, "%d", &k) != 1 || k < 1 || k > N) {
                judge_exit(0, "op=2, read k failed");
            }
            if ((S += k) > S_) {
                judge_exit(0, "s out of limits");
            }
            for (int j = 1; j <= k; j ++) {
                if (fscanf(fout, "%d", &x) != 1 || x < 0 || x > N || !state[x]) {
                    judge_exit(0, "op=2, read x failed");
                }
                state[x] = 0;
                last_pos[x] = (last_pos[x] + rot - from_rot[x]) % N;
            }
        } else {
            if (fscanf(fout, "%d", &t) != 1 || t < 1 || t >= N) {
                judge_exit(0, "op=3, read t failed");
            }
            rot += t;
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    for (int x = 0; x < N; x ++) {
        if (state[x] || last_pos[x] != x) {
            judge_exit(0, "wrong answer");
        }
    }
    judge_exit(full_score, "ok");
    return 0;
}