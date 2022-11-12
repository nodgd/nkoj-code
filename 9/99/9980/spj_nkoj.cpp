#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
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

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    
    fscanf(fin, "%lld%lld", &L, &R);
    N = R, P = get_prod(R);
    for (i64 i = 0, t = 1; i <= 18; i ++, t *= 10) {
        N -= N % t;
        if (N < L) break;
        i64 p = get_prod(N - 1);
        P = P < p ? p : P;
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