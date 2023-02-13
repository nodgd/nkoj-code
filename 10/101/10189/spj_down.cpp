#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(const char* rep) {
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 50 + 5;

int T, N, M, K;
int a[MAX_N][MAX_N], vis[MAX_N];

int main(int argc, char* argv[]) {
    if (argc == 1) {
        fin = fopen("matrix.in", "r");
        fout = fopen("matrix.out", "r");
    } else if (argc == 3) {
        fin = fopen(argv[1], "r");
        fout = fopen(argv[2], "r");
    } else {
        quitf("Parameter error");
    }
    if (!fin || !fout) {
        quitf("File error");
    }

    if (fscanf(fin, "%d", &T) != 1 || T < 0 || T > 50) {
        quitf("Invalid input: T");
    }
    for (int tid = 1; tid <= T; tid ++) {
        if (fscanf(fin, "%d%d", &N, &M) != 2 || 
            N < 1 || N > 50 || M < 1 || M > 50) {
            sprintf(buf, "Case %d: invalid input", tid);
            quitf(buf);
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (fscanf(fin, "%d", &a[i][j]) != 1 || 
                    a[i][j] < 1 || a[i][j] > N) {
                    sprintf(buf, "Case %d: invalid input", tid);
                    quitf(buf);
                }
            }
        }
        for (int j = 1; j <= M; j ++) {
            for (int i = 1; i <= N; i ++) {
                vis[i] = 0;
            }
            for (int i = 1; i <= N; i ++) {
                if (vis[a[i][j]]) {
                    sprintf(buf, "Case %d: invalid input", tid);
                    quitf(buf);
                }
            }
        }

        int Kmax = (N + 3) * (M + 3);
        if (fscanf(fout, "%d", &K) != 1 || 
            K < -1 || K > Kmax) {
            sprintf(buf, "Case %d: invalid output", tid);
            quitf(buf);
        }
        if (K == -1) {
            continue;
        }
        for (int i = 1; i <= K; i ++) {
            int x1, y1, x2, y2;
            if (fscanf(fout, "%d%d%d%d", &x1, &y1, &x2, &y2) != 4 ||
                x1 < 1 || x1 > N || x2 < 1 || x2 > N ||
                y1 < 1 || y1 > M || y2 < 1 || y2 > M ||
                x1 == x2 || y1 == y2) {
                sprintf(buf, "Case %d: invalid output", tid);
                quitf(buf);
            }
            swap(a[x1][y1], a[x2][y1]);
            swap(a[x1][y2], a[x2][y2]);
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (a[i][j] != i) {
                    sprintf(buf, "Case %d: wrong answer", tid);
                    quitf(buf);
                }
            }
        }
    }
    
    quitf("All accepted");
    return 0;
}