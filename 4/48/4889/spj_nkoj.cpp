#ifndef ANS_TABLE_
const int Q = 0;
const double ans[300005] = {
};
#endif

#include <cstdio>
#include <cstdlib>

using namespace std;

void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}
int main() {
    FILE *fout = fopen("output.txt", "r");
    static char buf[1 << 10];
    for (int i = 0; i < Q; i ++) {
        if (fscanf(fout, "%s", buf) != 1) judge_exit(0);
        if (ans[i] > 1e20) {
            if (buf[0] != 'N' || buf[1] != 'O' || buf[2] != 0) judge_exit(0);
        } else {
            int j, k = -1;
            for (j = 0; buf[j]; j ++) {
                if ((buf[j] < '0' || buf[j] > '9') && buf[j] != '-' && buf[j] != '.') judge_exit(0);
                if (buf[j] == '.') k = k < 0 ? j : 1e9;
            }
            if (j != k + 4) judge_exit(0);
            double x;
            sscanf(buf, "%lf", &x);
            if (abs(x - ans[i]) > 2e-3) judge_exit(0);
        }
    }
    if (fscanf(fout, "%s", buf) != -1) judge_exit(0);
    judge_exit(1);
    return 0;
}