#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout;
char fn[1000];

int main() {
    for (int sid = 0; sid <= 10; sid ++) {
        for (char pid = 'a'; pid <= 'z'; pid ++) {
            sprintf(fn, "data/pod%d%c.in", sid, pid);
            fin = fopen(fn, "r");
            if (!fin) continue;
            printf("fn=%s\n", fn);

            static int n, q;
            static char s[200000 + 5], x[50000 + 5];
            static int t[50000 + 5];
            int c[10] = {}, m = 0;
            fscanf(fin, "%d%d", &n, &q);
            fscanf(fin, "%s", s + 1);
            for (int i = 1; i <= n; i ++) {
                if (!c[s[i] - 96]) c[s[i] - 96] = ++ m;
                s[i] = c[s[i] - 96] + 96;
            }
            for (int i = 1; i <= q; i ++) {
                fscanf(fin, "%d%s", &t[i], &x[i]);
                if (!c[x[i] - 96]) c[x[i] - 96] = ++ m;
                x[i] = c[x[i] - 96] + 96;
            }
            fclose(fin);
            fin = fopen(fn + 1, "w");
            fprintf(fin, "%d %d %d\n", n, m, q);
            s[n + 1] = 0;
            fprintf(fin, "%s\n", s + 1);
            for (int i = 1; i <= q; i ++) {
                fprintf(fin, "%d %c\n", t[i], x[i]);
            }
            fclose(fin);
        }
    }
    return 0;
}