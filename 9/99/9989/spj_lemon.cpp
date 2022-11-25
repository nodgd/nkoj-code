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

const int MAX_N = 200000 + 5;

int N, M, Ans, A;
int a[MAX_N], al[MAX_N];
map<int,int> alast;
int bl[MAX_N], br[MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d", &N, &M);
    Ans = 0;
    for (int i = 1; i <= M << 1; i ++) {
        fscanf(fin, "%d%d", &bl[i], &br[i]);
        Ans += bl[i] == br[i];
    }
    if (Ans > M) {
        if (fscanf(fout, "%d", &Ans) != 1 || Ans != -1) {
            judge_exit(0, "wrong answer, expect '-1'");
        }
    } else {
        A = 1e9;
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 1 || a[i] > A) {
                judge_exit(0, "a[i] out of range");
            }
        }
        for (int i = 1; i <= N; i ++) {
            al[i] = alast.count(a[i]) ? alast[a[i]] : 0;
            al[i] = al[i] < al[i - 1] ? al[i - 1] : al[i];
            alast[a[i]] = i;
        }
        Ans = 0;
        for (int i = 1; i <= M << 1; i ++) {
            Ans += bl[i] <= al[br[i]];
        }
        if (Ans != M) {
            judge_exit(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}