#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 500000 + 5;
const int MAX_M = 1000000 + 5;

int N, M;
int s[MAX_N];
char d[MAX_M << 2];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    if (!fin || !fout) {
        judge_exit(0, "file error");
    }
    fscanf(fin, "%d%d", &N, &M);
    if (fscanf(fout, "%s", d) != 1) {
        judge_exit(0, "output not found");
    }
    if (strlen(d) != M) {
        judge_exit(0, "length != m");
    }
    for (int i = 0; i < M; i ++) {
        if (d[i] < '0' || d[i] > '1') {
            judge_exit(0, "must be 0 or 1");
        }
    }
    for (int i = 0; i < M; i ++) {
        int x, y, z, t;
        fscanf(fin, "%d%d%d", &x, &y, &z);
        if (d[i] == '1') t = x, x = y, y = t;
        s[x] += z, s[y] -= z;
    }
    for (int i = 1; i <= N; i ++) {
        if (abs(s[i]) != 1) {
            judge_exit(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", d) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}