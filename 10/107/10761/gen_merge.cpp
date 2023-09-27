#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

mt19937 Rand(0x107a);
int gr[50], cnt[50];

int main() {
    static char fn[1000];
    for (int pid = 1; pid <= 45; pid ++) {
        sprintf(fn, "data_old/in%02d.in", pid);
        FILE *f = fopen(fn, "r");
        int H, W, N, k = 0;
        fscanf(f, "%d%d%d", &H, &W, &N);
        fclose(f);
        if (H <= 100 && W <= 100 && N <= 100) {
            for (k = 3; cnt[k] >= 5; k --);
        } else {
            do {
                k = Rand() % 10 + 1;
            } while (k <= 3 || cnt[k] >= 5);
        }
        gr[pid] = k, cnt[k] ++;
        printf("gr[%d]=%d\n", pid, k);
    }

    for (int sid = 1; sid <= 10; sid ++) {
        printf("cnt[%d]=%d\n", sid, cnt[sid]);
        sprintf(fn, "data/%d.in", sid);
        FILE *fo = fopen(fn, "w");
        fprintf(fo, "%d\n", cnt[sid]);
        for (int pid = 1; pid <= 45; pid ++) {
            if (gr[pid] != sid) continue;
            sprintf(fn, "data_old/in%02d.in", pid);
            FILE *fi = fopen(fn, "r");
            int H, W, N, x, y;
            fscanf(fi, "%d%d%d", &H, &W, &N);
            fprintf(fo, "%d %d %d\n", H, W, N);
            for (int i = 1; i <= N; i ++) {
                fscanf(fi, "%d %d\n", &x, &y);
                fprintf(fo, "%d %d\n", x, y);
            }
            fclose(fi);
        }
        fclose(fo);
    }
    for (int sid = 1; sid <= 10; sid ++) {
        sprintf(fn, "data/%d.out", sid);
        FILE *fo = fopen(fn, "w");
        for (int pid = 1; pid <= 45; pid ++) {
            if (gr[pid] != sid) continue;
            sprintf(fn, "data_old/in%02d.out", pid);
            FILE *fi = fopen(fn, "r");
            int ans;
            fscanf(fi, "%d", &ans);
            fprintf(fo, "%d\n", ans);
            fclose(fi);
        }
        fclose(fo);
    }

    return 0;
}