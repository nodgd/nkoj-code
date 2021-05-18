#include <bits/stdc++.h>

using namespace std;

typedef double f64;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1000];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int N, D;
int a[MAX_N], fp[MAX_N][10];
f64 b[MAX_N], f[MAX_N][10];
int K, ans_d;
f64 ans_sum;

void solve() {
    for (int j = 0; j < 10; j ++) {
        f[0][j] = -1e7;
    }
    f[0][1] = 0;
    for (int i = 1; i <= N; i ++) {
        b[i] = log(a[i]);
        for (int j = 0; j < 10; j ++) {
            f[i][j] = f[i - 1][j];
            fp[i][j] = j;
        }
        for (int j = 0; j < 10; j ++) {
            int jj = a[i] * j % 10;
            if (f[i][jj] < f[i - 1][j] + b[i]) {
                f[i][jj] = f[i - 1][j] + b[i];
                fp[i][jj] = j;
            }
        }
    }
    if (f[N][D] <= 0) {
        return;
    }
    vector<int> ans;
    for (int i = N, d = D; i >= 1; i --) {
        int j = fp[i][d];
        if (f[i][d] >= f[i - 1][j] + b[i] - 1e-6) {
            ans.push_back(a[i]);
        }
        d = j;
    }
    if (ans.size() == 0) {
        f[N][D] = -1e7;
    }
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d", &N, &D);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    solve();

    if (fscanf(fout, "%d", &K) != 1) {
        judge_exit(0, "K not found");
    }
    if (f[N][D] <= 0) {
        if (K != -1) {
            sprintf(buf, "K=%d but expect -1", K);
            judge_exit(0, buf);
        }
    } else {
        if (K < 1 || K > N) {
            sprintf(buf, "K=%d but expect in range [%d,%d]", K, 1, N);
            judge_exit(0, buf);
        }
        multiset<int> sa;
        for (int i = 1; i <= N; i ++) {
            sa.insert(a[i]);
        }
        ans_d = 1, ans_sum = 0;
        for (int i = 1, x; i <= K; i ++) {
            if (fscanf(fout, "%d", &x) != 1) {
                sprintf(buf, "K=%d but x[%d] not found", K, i);
                judge_exit(0, buf);
            }
            if (sa.find(x) == sa.end()) {
                sprintf(buf, "x[%d]=%d not in origin array", i, x);
                judge_exit(0, buf);
            }
            sa.erase(sa.find(x));
            ans_d = ans_d * x % 10;
            ans_sum += log(x);
        }
        if (ans_d != D) {
            sprintf(buf, "the last digit of product is %d, but expect %d", ans_d, D);
            judge_exit(0, buf);
        }
        if (ans_sum < f[N][D] - 1e-5) {
            sprintf(buf, "product is not the largest");
            judge_exit(0, buf);
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    if (1) {
        sprintf(buf, "ok, K=%d", K);
        judge_exit(full_score, buf);
    }
    return 0;
}