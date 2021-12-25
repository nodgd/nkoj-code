#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

void judge_exit(double sco) {
    printf("%.1lf\n", sco);
    exit(0);
}

const int MAX_N = 100000 + 5;
const int MAX_M = 200000 + 5;

int N, M, A, B, C;
int color[MAX_N], fath[MAX_N];
int ex[MAX_M], ey[MAX_M];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    FILE *fin = fopen("input.txt", "r");
    FILE *fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0);

    fscanf(fin, "%d%d", &N, &M);
    fscanf(fin, "%d%d%d", &A, &B, &C);
    for (int i = 0; i < M; i ++) {
        fscanf(fin, "%d%d", &ex[i], &ey[i]);
    }

    int cnt[5] = {};
    for (int i = 0; i < N; i ++) {
        if (fscanf(fout, "%d", &color[i]) != 1) judge_exit(0);
        if (color[i] < 0 || color[i] > 3) judge_exit(0);
        cnt[color[i]] ++;
    }
    if (cnt[0] == N) judge_exit(0.5);
    if (cnt[0]) judge_exit(0);
    if (cnt[1] != A || cnt[2] != B || cnt[3] != C) judge_exit(0);

    for (int c = 1; c <= 3; c ++) {
        for (int i = 0; i < N; i ++) fath[i] = i;
        for (int i = 0; i < M; i ++) {
            if (color[ex[i]] == c || color[ey[i]] == c) {
                fath[get_fath(ex[i])] = get_fath(ey[i]);
            }
        }
        int t = -1, ok = 1;
        for (int i = 0; i < N && ok; i ++) {
            if (color[i] == c) {
                int j = get_fath(i);
                if (t == -1) t = j;
                else if (t != j) ok = 0;
            }
        }
        cnt[0] += ok;
    }
    judge_exit(cnt[0] >= 2);
    return 0;
}