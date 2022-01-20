#include <bits/stdc++.h>

using namespace std;

char fn[100], buf[1000];
int N, M, Q;

void judge_diff() {
    FILE *f1 = fopen("std1.out", "r");
    FILE *f2 = fopen("my-2.out", "r");
    double x1, x2, x, d;
    for (int i = 1; i <= Q; i ++) {
        if (fscanf(f1, "%lf", &x1) != 1) {
            printf("ans1[%d] not found\n", i);
            return;
        }
        if (fscanf(f2, "%lf", &x2) != 1) {
            printf("ans2[%d] not found\n", i);
            return;
        }
        d = abs(x1 - x2);
        x = max(abs(x1), abs(x2));
        d /= max(1., x);
        if (d > 1e-7) {
            printf("ans1[%d]=%.20lf, ans2[%d]=%.20lf\n", i, x1, i, x2);
            return;
        }
    }
    printf("judge_ok\n");
}

int main() {
    // system("g++ std1.cpp -o std1.exe -O2 -Wl,--stack=262144000");
    // system("g++ std2.cpp -o std2.exe -O2 -Wl,--stack=262144000");
    // system("g++ std3.cpp -o std3.exe -O2 -Wl,--stack=262144000");
    system("g++ my-2.cpp -o my-2.exe -O2 -Wl,--stack=262144000");
    for (int sid = 1; sid <= 4; sid ++) {
        for (int pid = 1; pid <= 99; pid ++) {
            sprintf(fn, "data/%d-%02d.in", sid, pid);
            FILE *f = fopen(fn, "r");
            if (f == NULL) continue;
            fscanf(f, "%d%d%d", &N, &M, &Q);
            fclose(f);

            printf("fn=%s, N=%d,M=%d,Q=%d\n", fn, N, M, Q);

            sprintf(buf, "std1.exe < %s > std1.out", fn);
            system(buf);
            sprintf(buf, "my-2.exe < %s > my-2.out", fn);
            system(buf);

            judge_diff();
            // sprintf(buf, "cp std1.out data/%d-%02d.ans", sid, pid);
            // system(buf);
            
            // system("pause");
        }
    }
    return 0;
}