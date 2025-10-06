#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100 + 5;
typedef vector<int> v32;

int N;
char f[MAX_N][MAX_N];
v32 v[MAX_N];

void check(const v32 &a, const v32 &b) {
    int na = a.size(), nb = b.size();
    long long cnt = 0;
    for (int i = 0, j = 0; i < na || j < nb; ) {
        if (i < na && (j > nb || a[i] <= b[j])) {
            cnt += j, i ++;
        } else {
            j ++;
        }
    }
    if (cnt * 2 <= 1ll * na * nb) {
        quitf(0, buf);
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%s", f[i] + 1);
    }
    for (int i = 1, sk = 0, k; i <= N; i ++) {
        if (fscanf(fout, "%d", &k) != 1 || k < 1 || k > 1e5) {
            quitf(0, "read k failed");
        }
        if ((sk += k) > 1e5) {
            quitf(0, "sum(k)>1e5");
        }
        v[i].resize(k);
        for (int &x: v[i]) {
            if (fscanf(fout, "%d", &x) != 1 || x < 1 || x > 1e9) {
                quitf(0, "read v[i] failed");
            }
        }
        sort(v[i].begin(), v[i].end());
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (f[i][j] == '1') {
                sprintf(buf, "wrong answer, vec[%d]<=vec[%d] but expect >", i, j);
                check(v[i], v[j]);
            }
        }
    }
    quitf(1, "ok");
    return 0;
}