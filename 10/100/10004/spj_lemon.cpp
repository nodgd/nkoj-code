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
const int A = 1e9;

int N, a[MAX_N], b[MAX_N];

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}
bool check() {
    if (N >= 4) return false;
    if (N == 1) {
        if (a[1] && !is_prime(a[1])) return false;
    }
    if (N == 2) {
        if (a[1] && a[1] != 2) {
            if (a[2] && a[2] != 2) return false;
            if (!is_prime(a[1]) || !is_prime(a[1] + 2)) return false;
        }
        if (a[2] && a[2] != 2) {
            if (!is_prime(a[2]) || !is_prime(a[2] + 2)) return false;
        }
    }
    if (N == 3) {
        if (a[1] && a[1] != 2) return false;
        if (a[2] && a[2] != 3) return false;
        if (a[3] && a[3] != 2) return false;
    }
    return true;
}
int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }

    if (!check()) {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Impossible")) {
            judge_exit(0, "wrong answer, expect 'Impossible'");
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &b[i]) != 1) {
                sprintf(buf, "read b[%d] failed", i);
                judge_exit(0, buf);
            }
            if (a[i] && a[i] != b[i]) {
                sprintf(buf, "wrong anwer, a[%d]=%d, b[%d]=%d", i, a[i], i, b[i]);
                judge_exit(0, buf);
            }
        }
        for (int l = 1; l <= N; l ++) {
            for (int r = l, s = b[l]; r <= N; r ++, s += b[r]) {
                if (!is_prime(s)) {
                    sprintf(buf, "wrong answer, sum(%d,%d)=%d is not prime", l, r, s);                    
                    judge_exit(0, buf);
                }
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(full_score, "ok");
    return 0;
}