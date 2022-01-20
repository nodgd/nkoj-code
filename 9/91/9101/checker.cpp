#include <bits/stdc++.h>

using namespace std;

char fn[100], buf[1000];
int N, M, Q;

int main(int argc, char* argv[]) {
    assert(argc == 3);
    FILE *f1 = fopen(argv[1], "r");
    FILE *f2 = fopen(argv[2], "r");
    if (!f1 || !f2) {
        printf("file not found\n");
        return 0;
    }
    FILE *fi = fopen("datax.in", "r");
    fscanf(fi, "%d%d%d", &N, &M, &Q);
    fclose(fi);

    double x1, x2, x, d;
    for (int i = 1; i <= Q; i ++) {
        if (fscanf(f1, "%lf", &x1) != 1) {
            printf("ans1[%d] not found\n", i);
            return 0;
        }
        if (fscanf(f2, "%lf", &x2) != 1) {
            printf("ans2[%d] not found\n", i);
            return 0;
        }
        d = abs(x1 - x2);
        x = max(abs(x1), abs(x2));
        d /= max(1., x);
        // printf("x1=%.10lf, x2=%.10lf, d=%.10lf\n", x1, x2, d);
        if (d > 1e-7) {
            printf("ans1[%d]=%.16lf, ans2[%d]=%.16lf\n", i, x1, i, x2);
        }
    }
    printf("judge_ok\n");
    return 0;
}
