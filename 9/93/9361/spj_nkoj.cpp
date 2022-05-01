#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

int N, K;
int a[1 << 18 | 5];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    fscanf(fin, "%d%d", &N, &K);
    if (N > 1 && K == N || (~K & 1)) {
        if (fscanf(fout, "%s", buf) != 1) {
            judge_exit(0, "invalid output Line 1");
        }
        if (strcmp(buf, "No")) {
            judge_exit(0, "expect 'No'");
        }
    } else {
        if (fscanf(fout, "%s", buf) != 1) {
            judge_exit(0, "invalid output Line 1");
        }
        if (strcmp(buf, "Yes")) {
            judge_exit(0, "expect 'No'");
        }
        for (int i = 0; i < 1 << N; i ++) {
            if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 0 || a[i] >= 1 << N) {
                judge_exit(0, "invalid output a[i]");
            }
        }
        a[1 << N] = a[0];
        for (int i = 0; i < 1 << N; i ++) {
            if (__builtin_popcount(a[i] ^ a[i + 1]) != K) {
                judge_exit(0, "wrong answer");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}