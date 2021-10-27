#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
FILE *fin, *fout;
char buf[1 << 20];

void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

int main() {
    i64 N = 0, x = 0, y = 0, K = 0, t = 0;
    fin = fopen("input.txt", "r");
    fscanf(fin, "%lld", &N);
    fclose(fin);

    fout = fopen("output.txt", "r");
    if (fscanf(fout, "%lld", &K) != 1 || K < 0 || K > 130) {
        judge_exit(0, "K error");
    }
    for (int i = 1; i <= K; i ++) {
        if (fscanf(fout, "%lld", &t) != 1 || t < 1 || t > 4) {
            sprintf(buf, "t[%d] error", i);
            judge_exit(0, buf);
        }
        if (t == 1) {
            x ++;
        } else if (t == 2) {
            y ++;
            y = min(y, N + 1);
        } else if (t == 3) {
            x += y;
        } else if (t == 4) {
            y += x;
            y = min(y, N + 1);
        }
        if (x > N) {
            judge_exit(0, "wrong answer");
        }
    }
    if (x != N) {
        judge_exit(0, "wrong answer");
    }
    judge_exit(1, "ok");
    return 0;
}