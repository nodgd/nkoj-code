#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];

void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;

int N, a[MAX_N], b[MAX_N], c[MAX_N], v[MAX_N];
long long A, B;

int check() {
    static pair<int,int> p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        p[i] = make_pair(a[i], b[i]);
    }
    sort(p + 1, p + 1 + N);
    long long CP = 0, CN = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = p[i].second; j >= 1; j -= j & -j) CP += c[j];
        for (int j = p[i].second; j <= N; j += j & -j) c[j] ++;
    }
    CN = N * (N - 1ll) / 2 - CP;
    if ((A + B + CN) % 2) return 0;
    if (CN > A + B) return 0;
    if (A + B > 2 * CP + CN) return 0;
    if (abs(A - B) > CN) return 0;
    return 1;
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%lld%lld", &N, &A, &B);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &b[i]);
    }

    int Ans = check(), ans = 0, sco = full_score / 4;;
    if (Ans == 0) {
        if (fscanf(fout, "%d", &ans) != 1 || ans != -1) {
            quitf(0, "wrong answer, expect -1");
        }
        if (fscanf(fout, "%s", buf) != -1) {
            quitf(0, "extra output");
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &c[i]) != 1 || c[i] < 1 || c[i] > N || v[c[i]]) {
                quitf(0, "wrong answer, expect permutation");
            }
            v[c[i]] = 1;
        }
        if (fscanf(fout, "%s", buf) != -1) {
            quitf(0, "extra output");
        }

        for (int i = 1; i <= N; i ++) v[i] = a[c[i]];
        for (int i = 1; i <= N; i ++) a[i] = v[i];
        for (int i = 1; i <= N; i ++) v[i] = b[c[i]];
        for (int i = 1; i <= N; i ++) b[i] = v[i];
        for (int i = 1; i <= N; i ++) c[i] = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = a[i]; j <= N; j += j & -j) A -= c[j];
            for (int j = a[i]; j >= 1; j -= j & -j) c[j] ++;
        }
        if (A) quitf(sco, "wrong answer, ... != A");
        for (int i = 1; i <= N; i ++) c[i] = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = b[i]; j <= N; j += j & -j) B -= c[j];
            for (int j = b[i]; j >= 1; j -= j & -j) c[j] ++;
        }
        if (B) quitf(sco, "wrong answer, ... != B");
    }
    quitf(full_score, "ok");
    return 0;
}