#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <cmath>

using namespace std;

FILE *fin, *fout;
char buf[128 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;



bool check_impossible(i64 a, i64 b, i64 c, i64 d) {
    auto gao = [] (i64 x) -> i64 {
        i64 X = (int)(sqrt(x * 2 + 0.1));
        for (X ++; X * (X + 1) / 2 > x; X --);
        return X * (X + 1) / 2 != x ? -1 : X + 1;
    };
    if (a + b + c + d == 0) return 0;
    i64 A = gao(a), D = gao(d);
    if (a == 0) A = b + c > 0;
    if (d == 0) D = b + c > 0;
    if (A == -1 || D == -1 || A * D != b + c) return 1;
    return 0;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    int T, a, b, c, d;
    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d%d%d", &a, &b, &c, &d);
        if (check_impossible(a, b, c, d)) {
            if (fscanf(fout, "%s", buf) != 1 || string(buf) != "impossible") {
                judge_exit(0, "read 'impossible' failed");
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1) {
                judge_exit(0, "read output failed");
            }
            int len = strlen(buf);
            int cnt[2][2] = {0, 0, 0, 0};
            int num[2] = {0, 0};
            for (int i = 0; i < len; i ++) {
                if (buf[i] != '0' && buf[i] != '1') {
                    judge_exit(0, "invalid output");
                }
                int x = buf[i] - '0';
                cnt[0][x] += num[0];
                cnt[1][x] += num[1];
                num[x] ++;
            }
            if (cnt[0][0] != a || cnt[0][1] != b || cnt[1][0] != c || cnt[1][1] != d) {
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