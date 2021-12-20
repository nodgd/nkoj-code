#include <cstdio>
#include <cstdlib>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
int full_score;
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

typedef long long i64;
int Q, D, L, N;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0, "file error");
    full_score = 1;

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