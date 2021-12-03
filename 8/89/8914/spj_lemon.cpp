#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

typedef long long i64;
int Q, D, L, N;

int main(int argc, char* argv[]) {
    if (argc != 7) judge_exit(0, "argc error");
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");
    if (!fin || !fout || !fsco || !frep) judge_exit(0, "file error");

    fscanf(fin, "%d%d%d", &Q, &D, &L);
    for (int i = 1; i <= Q; i ++) {
        fscanf(fin, "%d", &N);
        i64 k, x, y;
        if (fscanf(fout, "%d%lld", &k, &x) != 2) judge_exit(0, "invalid");
        if (k < 0 || k > 1500) judge_exit(0, "k out of range");
        if (x != 1) judge_exit(0, "jump begin error");
        for (int j = 1; j <= k; j ++) {
            if (fscanf(fout, "%lld", &y) != 1) judge_exit(0, "invalid");
            if (y < -1e18 || y > 1e18) judge_exit(0, "jump out of range");
            int ok = 0;
            if (min(abs(x), abs(x - D)) <= L && y == x - D) ok = 1;
            if (y == x * 2) ok = 1;
            if ((x % 3 + 3) % 3 == 1 && y == (x - 1) / 3) ok = 1;
            if (!ok) judge_exit(0, "jump disable");
            x = y;
        }
        if (x != N) judge_exit(0, "jump end error");
    }
    if (fscanf(fout, "%s", new char[1 << 20]) != -1) judge_exit(0, "extra output");
    judge_exit(full_score, "accepted");
    return 0;
}