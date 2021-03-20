#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 1000 + 5;

int N, K;
multiset<int> a;
bitset<MAX_N> f;
char buf[1 << 20];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &N);
    fclose(fin);

    if (fscanf(fout, "%d", &K) != 1) {
        judge_exit(0, "wrong format");
    }
    if (N == 2 && K != -1 || N != 2 && K != N + 2 >> 2) {
        judge_exit(0, "wrong answer: line 1");
    }
    if (N == 2) {
        if (fscanf(fin, "%s", buf) != -1) {
            judge_exit(0, "extra output in the end");
        }
        judge_exit(full_score, "ok");
    }
    for (int i = 1; i <= N; i ++) {
        a.insert(i);
    }
    for (int i = 1, x, y; i <= K; i ++) {
        if (fscanf(fout, "%d%d", &x, &y) != 2) {
            judge_exit(0, "wrong format");
        }
        if (!a.count(x)) {
            judge_exit(0, "wrong answer: x,y not found");
        }
        a.erase(a.find(x));
        if (!a.count(y)) {
            judge_exit(0, "wrong answer: x,y not found");
        }
        a.erase(a.find(y));
        a.insert(x + y);
    }
    f[0] = 1;
    for (multiset<int>::iterator it = a.begin(); it != a.end() && *it <= N + 1; it ++) {
        f |= f << *it;
    }
    if (f[N + 1]) {
        judge_exit(0, "wrong answer: wrong method");
    }
    if (fscanf(fin, "%s", buf) != -1) {
        judge_exit(0, "extra output in the end");
    }
    judge_exit(full_score, "ok");
    return 0;
}