const int TaskId = 0x0;

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout, *fzip;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
#ifdef DEBUG
    printf("%s\n", rep);
#endif
    exit(0);
}

const int MAX_T = 1000 + 5;
const int MAX_N = 4000 + 5;
int TaskId_, K, T, N;
char msg[MAX_T][MAX_N], tmp[MAX_N];
int Id[MAX_T], p[MAX_N], v[MAX_N], nv;

void shuffle_all() {
    srand(TaskId);
    for (int tid = 0; tid < T; tid ++) {
        int ty = rand() % 10;
        if (ty >= 5) ty = 2 + rand() % 2;
        for (int i = 0; i < N; i ++) p[i] = i;
        if (ty == 0) {
        } else if (ty == 1) {
            for (int r = 0; r < 5; r ++) {
                for (int i = 0, j; i < N; i ++) {
                    for (int s = 0; s < 100; s ++) {
                        j = i - K + rand() % (K * 2 + 1);
                        if (j < 0 || j >= N || i == j) continue;
                        if (p[j] - i > K || p[j] - i < -K) continue;
                        if (p[i] - j > K || p[i] - j < -K) continue;
                        swap(p[i], p[j]);
                        break;
                    }
                }
            }
        } else if (ty == 2) {
            for (nv = 0; nv < K; nv ++) v[nv] = nv;
            for (int i = 0, j; i < N; i ++) {
                if (i + K < N) v[nv ++] = i + K;
                if (v[j = 0] != i - K) j = rand() % nv;
                p[i] = v[j];
                for (nv --; j < nv; j ++) v[j] = v[j + 1];
            }
        } else if (ty == 3) {
            for (int k = 0; k + K * 2 <= N; k += K * 2) {
                for (int i = k; i < k + K; i ++) {
                    swap(p[i], p[i + K]);
                }
            }
        } else if (ty == 4) {
            for (int k = 0; k + K < N; k += K + 1) {
                reverse(p + k, p + k + K + 1);
            }
        }
        for (int i = 0; i < N; i ++) tmp[p[i]] = msg[tid][i];
        for (int i = 0; i < N; i ++) msg[tid][i] = tmp[i];
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
#ifdef DEBUG
    fzip = fopen("nodgd_akioi_p11692.txt", "w");
#else
    fzip = fopen("C:/Website/TouchStone/App_Data/Judge/nodgd_akioi_p11692.txt", "w");
#endif

    fscanf(fin, "%*s");
    fscanf(fin, "%d%d%d", &TaskId_, &K, &T);
    if (TaskId != TaskId_) {
        quitf(0, "judge error, TaskId");
    }

    if (fscanf(fout, "%d", &N) != 1) {
        quitf(0, "invalid output, read n");
    }
    if (N < 1 || N > 4000) {
        quitf(0, "invalid output, n out of range [1, 4000]");
    }
    for (int tid = 0; tid < T; tid ++) {
        if (fscanf(fout, "%s", buf) != 1) {
            quitf(0, "invalid output, read string");
        }
        int len = strlen(buf);
        if (len != N) {
            quitf(0, "invalid output, string length != n");
        }
        for (int i = 0; i < N; i ++) {
            if (buf[i] < '0' || buf[i] > '1') {
                quitf(0, "invalid output, string not 01");
            }
            msg[tid][i] = buf[i];
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    shuffle_all();

    srand(0x11692 + TaskId);
    for (int i = 0; i < T; i ++) {
        int j = rand() % (i + 1);
        Id[i] = Id[j], Id[j] = i;
    }
    fprintf(fzip, "receive\n");
    fprintf(fzip, "%d %d %d\n", TaskId, K, T);
    for (int tid = 0; tid < T; tid ++) {
        fprintf(fzip, "%s\n", msg[Id[tid]]);
    }
    fclose(fzip);

    quitf(1, "ok");
}