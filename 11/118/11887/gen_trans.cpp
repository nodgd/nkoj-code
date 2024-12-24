#include <bits/stdc++.h>

using namespace std;

char fn[1000];

int N, M;
int e[23333][4];

int main() {
    for (int pid = 1; pid <= 67; pid ++) {
        sprintf(fn, "td/TestData%03d.in", pid);
        FILE *fin = fopen(fn, "r");
        if (!fin) continue;
        int bad = 0;
        assert(fscanf(fin, "%d%d", &N, &M) == 2);
        for (int i = 1; i <= M; i ++) {
            assert(fscanf(fin, "%d%d%d%d", &e[i][0], &e[i][1], &e[i][2], &e[i][3]) == 4);
            assert(1 <= e[i][0] && e[i][0] <= N);
            assert(0 <= e[i][1] && e[i][1] <= 2);
            assert(1 <= e[i][2] && e[i][2] <= N);
            assert(0 <= e[i][3] && e[i][3] <= 2);
            if (e[i][0] == e[i][2]) {
                bad = 2;
                break;
            } else if (e[i][0] > e[i][2]) {
                swap(e[i][0], e[i][2]);
                swap(e[i][1], e[i][3]);
                bad = 1;
            }
        }
        fclose(fin);
        if (bad == 2) {
            printf("%s gg\n", fn);
            continue;
        }
        if (bad == 1) {
            printf("%s bad\n", fn);
        }
        sprintf(fn, "tnd/%03d.in", pid);
        fin = fopen(fn, "w");
        fprintf(fin, "%d %d\n", N, M);
        for (int i = 1; i <= M; i  ++) {
            fprintf(fin, "%d %d %d %d\n", e[i][0], e[i][1], e[i][2], e[i][3]);
        }
        fclose(fin);
        sprintf(fn, "ljr.exe < tnd/%03d.in > tnd/%03d.out", pid, pid);
        system(fn);
    }
}