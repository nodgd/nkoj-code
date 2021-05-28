#ifndef ANS_VALUE_
#define ANS_VALUE_
int Ans = 0;
#endif

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];

void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 500 + 5;

int N, M, K;
int c[MAX_N];
struct Edge {
    int x, y, z, f;
} e[MAX_N];
int ans, fath[MAX_N];

int get_fath(int i) {
    return i == fath[i] ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    fin = fopen("input.txt", "r");
    fscanf(fin, "%d%d%d", &N, &M, &K);
    for (int i = 1; i <= K; i ++) {
        fscanf(fin, "%d", &c[i]);
    }
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d%d%d", &e[i].x, &e[i].y, &e[i].z);
    }
    fclose(fin);

    fout = fopen("output.txt", "r");
    if (fscanf(fout, "%d", &ans) != 1 || ans != Ans) {
        judge_exit(0, "wrong answer: line 1");
    }
    for (int i = 1, j, last_j = 0; i <= ans; i ++, last_j = j) {
        if (fscanf(fout, "%d", &j) != 1 || j <= last_j || j > M) {
            judge_exit(0, "wrong answer: line 2");
        }
        e[j].f = 1;
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= M; i ++) {
        if (e[i].f) continue;
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x == y) {
            judge_exit(0, "wrong answer: circle");
        }
        if (-- c[e[i].z] < 0) {
            judge_exit(0, "wrong answer: cnt > c[i]");
        }
        fath[x] = y;
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "wrong answer: extra output");
    }
    judge_exit(1, "ok");
    return 0;
}