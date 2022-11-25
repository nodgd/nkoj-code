#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco * full_score);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

typedef long long i64;

i64 L, R, N, P;
char s[1000];

i64 get_prod(i64 x) {
    i64 res = 0;
    for (; x; x /= 10) {
        res *= x % 10;
    }
    return res;
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");
    
    fscanf(fin, "%lld%lld", &L, &R);
    N = R, P = get_prod(R);
    for (i64 i = 0, t = 1; i <= 18; i ++, t *= 10) {
        N -= N % t;
        if (N < L) break;
        P = max(P, get_prod(N - 1));
    }
    
    if (fscanf(fout, "%lld", &N) != 1) {
        judge_exit(0, "read N error");
    }
    i64 p = get_prod(N);
    if (p < P) {
        judge_exit(0, "wrong answer");
    }
    if (p > P) {
        judge_exit(0, "judge error");
    }
    judge_exit(1, "ok");
    return 0;
}