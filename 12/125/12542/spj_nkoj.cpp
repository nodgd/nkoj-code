#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 50 + 5;
const int MAX_M = 10 + 5;

int N, M, Ans, K;
int m[55], c[55][15];
int a[505];

int solve() {
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < M; j ++) {
            a[(i - 1) * M + j] = c[i][j];
        }
    }
    sort(a, a + N * M);
    int x = 0, y = 0, z = 0;
    for (int i = 0; i < N * M; i ++) {
        if (a[i] == x && y < M) {
            y ++;
        } else {
            z ++, x = a[i], y = 1;
            if (z > N + 2) return -1;
        }
    }
    return 0;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < M; j ++) {
            fscanf(fin, "%d", &c[i][j]);
            m[i] = M;
        }
    }
    Ans = solve();

    if (Ans == -1) {
        if (fscanf(fout, "%d", &K) != 1 || K != -1) {
            quitf(0, "wrong answer, expect -1");
        }
    } else {
        if (fscanf(fout, "%d", &K) != 1 || K < 0 || K > 1e6) {
            quitf(0, "wrong answer, expect [0,1e6]");
        }
        for (int i = 1; i <= K; i ++) {
            int x, y;
            if (fscanf(fout, "%d%d", &x, &y) != 2 || 
                x < 0 || x > N + 1 || y < 0 || y > N + 1) {
                quitf(0, "wrong answer, expect [0,N+1]");
            }
            if (x - y != 1 && y - x != 1 || m[x] == 0 || m[y] == M) {
                quitf(0, "wrong answer, bad move");
            }
            m[x] --;
            c[y][m[y]] = c[x][m[x]];
            c[x][m[x]] = 0;
            m[y] ++;
        }
        for (int i = 0; i <= N + 1; i ++) {
            for (int j = 0; j < m[i]; j ++) {
                if (c[i][j] != c[i][0]) {
                    quitf(0, "wrong answer, final");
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