#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

using namespace std;

FILE *fin, *fout;
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1000000 + 5;

int N;
int a[MAX_N], b[MAX_N];
int p[MAX_N], q[MAX_N];
vector<int> s[MAX_N];

int solve() {
    for (int i = 1; i <= N; i ++) {
        p[a[i]] ++, p[b[i]] --;
    }
    for (int i = 1; i <= N; i ++) {
        if (p[i]) {
            return -1;
        }
    }
    int M = 0;
    for (int i = 1; i <= N; i ++) {
        M = max(M, a[i]);
        M = max(M, b[i]);
    }
    if (M <= 2) {
        for (int i = 1; i <= N; i ++) {
            if (b[i] != a[N - i + 1]) {
                return 2;
            }
        }
        return 1;
    }
    for (int i = 1; i <= N; i ++) {
        if (p[a[i]] || q[b[i]]) {
            return N;
        }
        p[a[i]] = i, q[b[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        q[a[i]] = i;
    }
    M = 0;
    for (int i = 1; i <= N; i ++) {
        int j = q[b[i]];
        int k = lower_bound(p, p + M + 1, j) - p;
        p[k] = j, M = max(M, k);
    }
    return M;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &b[i]);
    }

    int Klim = solve(), K;
    if (fscanf(fout, "%d", &K) != 1) {
        quitf(0, "invalid output, read K");
    }
    if (Klim == -1) {
        if (K != -1) {
            quitf(0, "wrong answer, expect -1");
        }
    } else {
        if (K == -1 || K > Klim) {
            quitf(0, "wrong answer, bad K");
        }
        for (int i = 1, k; i <= N; i ++) {
            if (fscanf(fout, "%d", &k) != 1 || k < 1 || k > K) {
                quitf(0, "invalid output, read c[i]");
            }
            s[k].push_back(a[i]);
        }
        for (int i = 1, k; i <= N; i ++) {
            if (fscanf(fout, "%d", &k) != 1 || k < 1 || k > K) {
                quitf(0, "invalid output, read d[i]");
            }
            if (s[k].empty() || s[k].back() != b[i]) {
                quitf(0, "wrong answer, bad scheme");
            }
            s[k].pop_back();
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}