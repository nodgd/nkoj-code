#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 200000 + 5;

int N, K;
int a[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0);

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N << 1; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    fclose(fin);

    if (fscanf(fout, "%d", &K) != 1 || K < 0 || K > N) judge_exit(0);
    for (int i = 1, x, t; i <= K; i ++) {
        if (fscanf(fout, "%d", &x) != 1 || x < 1 || x >= N << 1) judge_exit(0);
        t = a[x], a[x] = a[x + 1], a[x + 1] = t;
    }
    for (int i = 1; i <= N << 1; i += 2) {
        if (a[i + 0] >= a[i + 1]) judge_exit(0);
        if (i + 2 <= N << 1 && a[i + 1] <= a[i + 2]) judge_exit(0);
    }
    if (fscanf(fout, "%s", buf) != -1) judge_exit(0);
    judge_exit(1);
    return 0;
}