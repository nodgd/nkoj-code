#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <random>

using namespace std;

FILE *fin, *fout, *fzip;
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
#ifdef DEBUG
    printf("%s\n", rep);
#endif
    exit(0);
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    static int T, nk[300005][2];
    static vector<int> arr[300005];
    int n, k, x;
    fscanf(fin, "%d%d", &x, &T);

    static int Id[300005];
    for (int i = 1; i <= T; i ++) Id[i] = i;
    shuffle(Id + 1, Id + 1 + T, mt19937(0x11973));
    
    for (int tid = 1; tid <= T; tid ++) {
        int id = Id[tid];
        fscanf(fin, "%d%d", &n, &k);
        nk[id][0] = n;
        nk[id][1] = k;
        for (int i = 0; i < k; i ++) {
            fscanf(fin, "%d", &x);
        }
        int la = 0;
        for (int i = 0; i < k; i ++) {
            if (fscanf(fout, "%d", &x) != 1) {
                quitf(0, "invalid output, read x failed");
            }
            if (x < 1 || x > n) {
                quitf(0, "invalid output, out of range");
            }
            if (x <= la) {
                quitf(0, "invalid output, not increasing");
            }
            arr[id].push_back(x);
            la = x;
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

#ifdef DEBUG
    fzip = fopen("nodgd_akioi_p11973.txt", "w");
#else
    fzip = fopen("C:/Website/TouchStone/App_Data/Judge/nodgd_akioi_p11973.txt", "w");
#endif
    fprintf(fzip, "2\n");
    fprintf(fzip, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        n = nk[tid][0];
        k = nk[tid][1];
        fprintf(fzip, "%d %d\n", n, k);
        for (int i = 0; i < k; i ++) {
            fprintf(fzip, "%d%c", arr[tid][i], i + 1 < k ? ' ' : '\n');
        }
    }
    fclose(fzip);
    
    quitf(1, "ok");
    return 0;
}
