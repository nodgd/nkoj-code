#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

FILE *fin, *fout;
int full_score;
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}
int read_int(FILE *&f, int l = INT_MIN, int r = INT_MAX) {
    int x = 0;
    if (fscanf(f, "%d", &x) != 1) judge_exit(0, "Read int failed");
    if (x < l || x > r) judge_exit(0, "Read int out of range");
    return x;
}

int N, K, a[MAX_N];
char so[100], sa[100], buf[1 << 20];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    full_score = 1;

    if (fscanf(fout, "%s", so) != 1 || strcmp(so, "Yes")) judge_exit(0, "WA: Yes != No");
    N = read_int(fin);
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int(fout, 0, 2e6);
    }
    for (int i = 1; i < N; i ++) {
        int x = read_int(fin), y = read_int(fin);
        if (abs(a[x] - a[y]) != 1) judge_exit(0, "WA: differ != 1");
    }
    K = read_int(fin);
    for (int i = 1; i <= K; i ++) {
        int v = read_int(fin), p = read_int(fin);
        if (a[v] != p) judge_exit(0, "WA: a[v] != p");
    }
    if (fscanf(fout, "%s", buf) != EOF) judge_exit(0, "Extra output");
    judge_exit(full_score, "AC: Yes");
    return 0;
}