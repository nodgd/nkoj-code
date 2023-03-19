#include <bits/stdc++.h>

using namespace std;

char fn[1000];
const int MAX_N = 100000 + 5;
int N, M, Q;
int ans[MAX_N];
char spj[1 << 20];
int len;

int main() {
    FILE *ftmp = fopen("spj_template.cpp", "r");
    fscanf(ftmp, "%[^\n]\n", spj);
    len = fread(spj, 1, 1 << 20, ftmp);
    printf("len=%d\n", len);
    for (int pid = 1; pid <= 6; pid ++) {
        sprintf(fn, "data/%d.in", pid);
        FILE *fin = fopen(fn, "r");
        fscanf(fin, "%d%d%d", &N, &M, &Q);
        for (int i = 0; i <= Q + 1; i ++) ans[i] = 0;
        fclose(fin);

        for (int qid = 0; qid < 10; qid ++) {
            sprintf(fn, "data/%d-%d.out", pid, qid);
            FILE *fout = fopen(fn, "r");
            if (!fout) continue;
            int x, y;
            while (fscanf(fout, "qid=%d, ans=%d\n", &x, &y) == 2) {
                ans[x] = y;
            }
            fclose(fout);
        }
        for (int i = 0; i <= Q; i ++) {
            assert(ans[i] > 0);
            assert(ans[i] >= ans[i + 1]);
        }

        sprintf(fn, "data/%d.ans", pid);
        FILE *fspj = fopen(fn, "w");
        fprintf(fspj, "const int Ans[] = {\n");
        for (int i = 0; i <= Q; i ++) {
            fprintf(fspj, "%d,\n", ans[i]);
        }
        fprintf(fspj, "};\n");
        fwrite(spj, 1, len, fspj);
        fclose(fspj);
    }
    return 0;
}