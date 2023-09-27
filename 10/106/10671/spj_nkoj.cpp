#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 1000 + 5;

int N, K;
i64 a[MAX_N], b[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%lld", &a[i]);
    }

    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%lld", &b[i]);
    }
    fclose(fin);

    int ans = 1;
    map<i64,i64> f;
    for (int i = 1; i <= N; i ++) {
        if (f.count(a[i]) && f[a[i]] != b[i]) {
            ans = 0;
        }
        f[a[i]] = b[i];
    }

    if (fscanf(fout, "%s", buf) != 1 || (strcmp(buf, "Yes") && strcmp(buf, "No"))) {
        quitf(0, "invalid Yes or No");
    }
    if (!ans) {
        if (strcmp(buf, "No")) {
            quitf(0, "wrong answer, expect No");
        }
    } else {
        if (strcmp(buf, "Yes")) {
            quitf(0, "wrong answer, expect Yes");
        }
        if (fscanf(fout, "%d", &K) != 1 || K < 0 || K > N) {
            quitf(0, "invalid K");
        }
        for (int k = 1; k <= K; k ++) {
            i64 x, y;
            if (fscanf(fout, "%lld%lld", &x, &y) != 2 ||
                x < 0 || x >= y || y > 1e18) {
                quitf(0, "invalid x,y");
            }
            for (int i = 1; i <= N; i ++) {
                a[i] = (a[i] + x) % y;
            }
        }
        for (int i = 1; i <= N; i ++) {
            if (a[i] != b[i]) {
                quitf(0, "wrong answer, final");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}
