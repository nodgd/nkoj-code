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

const int MAX_N = 2000000 + 5;

int N, X;
int s[MAX_N];
char a[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    fscanf(fin, "%s", a + 1);
    if (fscanf(fout, "%d", &X) != 1 || X < 0 || X >= N * 2) {
        quitf(0, "invalid output");
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    long long cnt = 0;
    for (int i = 1, j = 0, k = 0; i < N * 2; i ++) {
        s[i] = s[i - 1] + (a[i] == 'W');
        for (; j < i && s[j] < s[i] - X; j ++);
        for (; k < i && s[k] <= s[i] - X; k ++);
        if (s[i] - s[j] == X) {
            if (k <= i - N + 1) {
                cnt += k - j;
            } else if (j <= i - N + 1) {
                cnt += i - N - j + 1;
            }
        }
        // printf("i=%d, s=%d, j=%d,k=%d, cnt=%lld\n", i, s[i], j, k, cnt);
    }
    if (cnt < N) {
        quitf(0, "wrong answer");
    }
    quitf(1, "ok");
    return 0;
}