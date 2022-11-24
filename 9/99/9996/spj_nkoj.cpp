#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <bitset>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 400 + 5;
const int MAX_K = 250000;

int N, K;
bitset<MAX_N> a[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d", &N);
    if (fscanf(fout, "%d", &K) != 1) {
        judge_exit(0, "read K failed");
    }
    if (K < 0 || K > MAX_K) {
        judge_exit(0, "K out of range");
    }
    for (int i = 0; i < N; i ++) {
        a[i].set(i);
    }
    for (int k = 1, i; k <= K; k ++) {
        if (fscanf(fout, "%d", &i) != 1) {
            judge_exit(0, "read i failed");
        }
        if (i < 0 || i >= N) {
            judge_exit(0, "i out of range");
        }
        a[i] ^= a[(i + 1) % N];
    }
    for (int i = 0; i < N; i ++) {
        if (!a[i][N - 1 - i] || a[i].count() != 1) {
            judge_exit(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}