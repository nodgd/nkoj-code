long long ANS = 0x0;

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
void judge_exit(int sco, const char* rep) {
    // printf("%d %s\n", sco, rep);
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 100000 + 5;

int N, K;
int a[MAX_N];
char s[MAX_N];
long long f, ans;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &K);
    if (fscanf(fout, "%lld", &ans) != 1) {
        judge_exit(0, "line 1 read error");
    }
    if (ans != ANS) {
        judge_exit(0, "line 1 wrong answer");
    }
    if (fscanf(fout, "%s", s + 1) != 1) {
        judge_exit(0, "line 2 read fail");
    }
    if (strlen(s + 1) != N) {
        judge_exit(0, "line 2 length error");
    }
    int k = 0;
    for (int i = 1; i <= N; i ++) {
        if (s[i] < 'A' || s[i] > 'B') {
            judge_exit(0, "neighter 'A' nor 'B'");
        }
        k += s[i] == 'A';
    }
    if (k != K) {
        judge_exit(0, "cnt('A')!=K");
    }
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    for (int i = 1, b; i <= N; i ++) {
        fscanf(fin, "%d", &b);
        if (s[i] == 'B') a[i] = b;
    }
    ans = f = 0;
    for (int i = 1; i <= N; i ++) {
        f += a[i];
        f = f < 0 ? 0 : f;
        ans = ans < f ? f : ans;
    }
    if (ans != ANS) {
        judge_exit(0, "ling 2 wrong answer");
    }
    if (fscanf(fout, "%s", s) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}