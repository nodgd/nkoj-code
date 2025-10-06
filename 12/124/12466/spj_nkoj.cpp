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

typedef long long i64;
const int N = 1000;
const i64 M = 1e18;

i64 a[N + 5];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%lld", &a[i]);
    }
    if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != N) {
        quitf(0, "read string failed");
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    i64 diff = 0, res = 0;
    for (int i = 0; i < N; i ++) {
        if (buf[i] < '0' || buf[i] > '2') {
            quitf(0, "not in range '0'~'2'");
        }
        if (buf[i] == '0') continue;
        diff = 1;
        if (buf[i] == '1') {
            res += a[i], res -= res >= M ? M : 0;
        } else {
            res -= a[i], res += res < 0 ? M : 0;
        }
    }
    if (!diff) {
        quitf(0, "wrong answer, S==T");
    }
    if (res) {
        quitf(0, "wrong answer, sum(S)!=sum(T)");
    }
    quitf(1, "ok");
    return 0;
}