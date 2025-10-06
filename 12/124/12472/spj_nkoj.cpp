#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1 << 20 | 5;

int T, N;
bool isp[MAX_N];
int a[MAX_N], vis[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    N = 1 << 20;
    for (int i = 2; i < N; i ++) {
        isp[i] = 1;
    }
    for (int i = 2; i < N; i ++) {
        if (isp[i]) {
            for (int j = i << 1; j < N; j += i) {
                isp[j] = 0;
            }
        }
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        if (N == 2) {
            if (fscanf(fout, "%d", &a[0]) != 1 || a[0] != -1) {
                quitf(0, "wrong answer, expect -1");
            }
        } else {
            for (int i = 0; i < N; i ++) {
                if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 0 || a[i] >= N || vis[a[i]] == tid) {
                    quitf(0, "read permutation failed");
                }
                vis[a[i]] = tid;
                if (i && !isp[a[i - 1] ^ a[i]]) {
                    quitf(0, "wrong answer, something not prime");
                }
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}