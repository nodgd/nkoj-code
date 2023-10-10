#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;

int N, a[MAX_N], b[MAX_N], vis[MAX_N];
set<int> s;
long long Ans, ans;

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &b[i]);
        Ans += abs(a[i] - b[i]);
    }

    if (fscanf(fout, "%lld", &ans) != 1) {
        quitf(0, "invalid output, line 1");
    }
    if (ans != Ans) {
        fprintf(stderr, "Ans=%lld, ans=%lld\n", Ans, ans);
        quitf(0, "wrong answer, line 1");
    }
    ans = 0;
    for (int i = 1; i <= N; i ++) {
        s.insert(a[i]);
    }
    for (int i = 1, k; i <= N; i ++) {
        if (fscanf(fout, "%d", &k) != 1 || k < 1 || k > N || vis[k]) {
            quitf(0, "invalid output, line 2");
        }
        vis[k] = 1;
        int x = -1, d = 2e9, dd = 2e9;
        auto it = s.upper_bound(b[k]);
        if (it != s.end()) {
            d = abs(*it - b[k]), x = *it;
        }
        if (it != s.begin()) {
            dd = abs(*-- it - b[k]);
            if (dd <= d) d = dd, x = *it;
        }
        ans += d;
        s.erase(x);
    }
    if (ans != Ans) {
        quitf(0, "wrong answer, method");
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    quitf(full_score, "ok");
    return 0;
}