#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 5000000 + 5;

int T, N, K;
int w[MAX_N];
char s[3][MAX_N];

bool solve() {
    int l = 0, r = 0, x, y;
    for (int i = 1; i <= N; i ++) {
        x = w[i] <= l ? l - w[i] :
            w[i] >= r ? w[i] - r :
            l + w[i] & 1;
        y = w[i] + r <= K ? w[i] + r :
            w[i] + l >= K ? K * 2 - w[i] - l :
            K - (K - w[i] - l & 1);
        l = x, r = y;
    }
    return l == 0;
}

void check_dis(const char* a, const char* b, int c) {
    int t = 0;
    for (int j = 0; j < K; j ++) {
        t += a[j] != b[j];
    }
    if (t != c) {
        quitf(0, "wrong answer, diff");
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }


    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &K);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d", &w[i]);
        }
        int Ans = solve();
        
        if (fscanf(fout, "%s", buf) != 1) {
            quitf(0, "invalid output, read YES/NO");
        }
        if (!Ans) {
            if (strcmp(buf, "NO")) {
                quitf(0, "wrong answer, expect NO");
            }
        } else {
            if (strcmp(buf, "YES")) {
                quitf(0, "wrong answer, expect YES");
            }
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%s", s[i & 1]) != 1 || strlen(s[i & 1]) != K) {
                    quitf(0, "invalid output, read string 01");
                }
                if (i == 1) strcpy(s[2], s[1]);
                if (i >= 2) check_dis(s[0], s[1], w[i - 1]);
                if (i == N) check_dis(s[N & 1], s[2], w[N]);
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}