#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

char fn[1000];
char a[MAX_N], b[MAX_N];
int N, M, ans;

int main() {
    for (int pid = 1, sid = 1; ; pid ++) {
        FILE *fin, *fout;
        for (; ; sid ++) {
            sprintf(fn, "d2p1/d2p1.%d-%02d.in", sid, pid);
            fin = fopen(fn, "r");
            if (fin) break;
            if (sid > 10) exit(0);
        }
        fscanf(fin, "%s%s", a, b);
        fclose(fin);
        N = strlen(a), M = strlen(b);
        if (M != 3) continue;

        sprintf(fn, "d2p1/d2p1.%d-%02d.out", sid, pid);
        fout = fopen(fn, "r");
        fscanf(fout, "%d", &ans);
        fclose(fout);

        if (!strcmp(b, "100") || !strcmp(b, "011")) {
            reverse(a, a + N);
            reverse(b, b + M);
        }
        if (!strcmp(b, "001") || !strcmp(b, "101")) {
            for (int i = 0; i < N; i ++) a[i] ^= 1;
            for (int i = 0; i < M; i ++) b[i] ^= 1;
        }
        if (!strcmp(b, "110") || !strcmp(b, "010")) {
            printf("sid=%d, pid=%d, b=%s\n", sid, pid, b);

            sprintf(fn, "data_old/%d-%03d.in", sid, pid);
            fin = fopen(fn, "w");
            fprintf(fin, "%s\n", a);
            fclose(fin);

            int x = b[0] == '0' ? ans : -1;
            int y = b[0] == '1' ? ans : -1;
            sprintf(fn, "data_old/%d-%03d.out", sid, pid);
            fout = fopen(fn, "w");
            fprintf(fout, "%d\n%d\n", x, y);
            fclose(fout);
        }
    }
    return 0;
}