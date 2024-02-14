#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 50 + 5;
const int MAX_M = 50 * 49 + 5;

int N, M, M_, L;
string a[MAX_M], b[MAX_M], s[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
        quitf(0, "wrong answer, expect Yes");
    }

    fscanf(fin, "%d", &N);
    M = N * (N - 1);
    for (int i = 0; i < M; i ++) {
        fscanf(fin, "%s", buf);
        a[i] = buf;
        L += a[i].length();
    }

    auto push = [] (const string &t) {
        L -= t.length();
        if (L < 0) {
            quitf(0, "wrong answer, length error 1");
        }
        b[M_ ++] = t;
    };
    for (int i = 0; i < N; i ++) {
        if (fscanf(fout, "%s", buf) != 1) {
            quitf(0, "invalid output, expect string");
        }
        s[i] = buf;
        for (int j = 0; j < i; j ++) {
            push(s[i] + s[j]);
            push(s[j] + s[i]);
        }
    }
    if (L != 0) {
        quitf(0, "wrong answer, length error 2");
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    sort(a, a + M);
    sort(b, b + M);
    for (int i = 0; i < M; i ++) {
        if (a[i] != b[i]) {
            quitf(0, "wrong answer, bad scheme");
        }
    }
    quitf(1, "ok");
    return 0;
}