#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 1000 + 5;
const int MAX_L = 1000 * 1001 / 2 + 5;
int N, L, a[MAX_L], cnt[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    L = N * (N + 1) >> 1;
    auto check = [] (int x, int y) {
        x -= y;
        x = x >= 0 ? x : -x;
        if (x < 1 || x > 2) {
            quitf(0, "wrong answer");
        }
    };
    for (int i = 1; i <= L; i ++) {
        if (fscanf(fout, "%d", &a[i]) != 1 || 
            a[i] < 1 || a[i] > N || ++ cnt[a[i]] > i) {
            quitf(0, "invalid output");
        }
        if (i > 1) {
            check(a[i - 1], a[i]);
        }
    }
    check(a[1], a[L]);
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}