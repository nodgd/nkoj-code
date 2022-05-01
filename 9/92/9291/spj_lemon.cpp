#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 500000 + 5;
int N, M;
set<pair<int,int>> edge;
int S, K, vis[MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");
    if (!fin || !fout) judge_exit(0, "file error");
    
    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        edge.insert(make_pair(x, y));
        edge.insert(make_pair(y, x));
    }
    fclose(fin);

    if (fscanf(fout, "%d%d", &S, &K) != 2 || 
        S < 1 || S > N || K < 0 || K > N * 4) {
        judge_exit(0, "line 1 wrong answer");
    }
    int a = S, b = S;
    vis[S] = 3;
    for (int i = 1; i <= K; i ++) {
        if (fscanf(fout, "%s", buf) != 1) {
            sprintf(buf, "line %d wrong answer", i + 1);
            judge_exit(0, "output too short");
        }
        if (strcmp(buf, "Swap") == 0) {
            swap(a, b), vis[a] |= 1, vis[b] |= 2;
        } else {
            int x;
            if (fscanf(fout, "%d", &x) != 1 || x < 1 || x > N) {
                judge_exit(0, "vertex not found or id out of range");
            }
            if (strcmp(buf, "Ran") == 0) {
                if (!edge.count(make_pair(a, x))) judge_exit(0, "edge not found");
                a = x, vis[a] |= 1;
            } else if (strcmp(buf, "Chen") == 0) {
                if (!edge.count(make_pair(b, x))) judge_exit(0, "edge not found");
                b = x, vis[b] |= 2;
            } else {
                judge_exit(0, "invalid opt name");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) judge_exit(0, "extra output");
    if (a != S || b != S) judge_exit(0, "must go back");
    int v = 3;
    for (int i = 1; i <= N; i ++) v &= vis[i];
    if (v != 3) judge_exit(0, "must visit all");
    if (K * 3 <= N * 8) judge_exit(full_score * 1.0, "ok");
    if (K * 4 <= N * 11) judge_exit(full_score * 0.7, "ok");
    if (K <= N * 3) judge_exit(full_score * 0.4, "ok");
    if (K <= N * 4) judge_exit(full_score * 0.2, "ok");
    judge_exit(0, "ok?");
    return 0;
}