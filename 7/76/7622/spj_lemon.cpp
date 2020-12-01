#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

const int MAX_N = 300000 + 5;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;

int N, A, B, a[MAX_N];
int F, f[MAX_N], G, g[MAX_N];
char buf[1 << 20];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d%d", &N, &A, &B);
    if (N < A + B - 1 || B < (N - 1) / A + 1) {
        int x = 0;
        if (fscanf(fout, "%d", &x) != 1 || x != -1) {
            judge_exit(0, "expect -1");
        }
        if (fscanf(fout, "%s", buf) != -1 && strlen(buf) > 0) {
            judge_exit(0, "output too much");
        }
        judge_exit(full_score, "ok");
        return 0;
    }

    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &a[i]) != 1) {
            judge_exit(0, "output too short");
        } else if (a[i] < 1 || a[i] > N || f[a[i]]) {
            judge_exit(0, "not permutation");
        }
        f[a[i]] = 1e9;
    }
    if (1) {
        if (fscanf(fout, "%s", buf) != -1 && strlen(buf) > 0) {
            judge_exit(0, "output too much");
        }
    }
    g[0] = 1e9;
    for (int i = 1; i <= N; i ++) {
        int l = 0, r = F;
        while (l < r) {
            int mid = l + r + 1 >> 1;
            if (f[mid] < a[i]) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        f[l + 1] = a[i];
        F = F <= l ? l + 1 : F;

        l = 0, r = G + 1;
        while (l < r) {
            int mid = l + r + 1 >> 1;
            if (g[mid] > a[i]) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        g[l + 1] = a[i];
        G = G <= l ? l + 1 : G;
    }
    if (F != A || G != B) {
        judge_exit(0, "wrong answer");
    }
    judge_exit(full_score, "ok");
    return 0;
}