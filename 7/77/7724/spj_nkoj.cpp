#include <cstdio>
#include <cstdlib>
#include <cstring>

const int MAX_N = 50 + 5;
const int MAX_M = 400 + 5;

int N, M, a[MAX_N][MAX_M], m[MAX_N];
int K;
FILE *fin, *fout;
char buf[1 << 10];

void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    
    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= M; ++j) {
            fscanf(fin, "%d", &a[i][j]);
        }
        m[i] = M;
    }
    m[N + 1] = 0;
    
    K = -1;
    if (fscanf(fout, "%d\n", &K) != 1 || K < 0 || K > 820000) {
        judge_exit(0);
    }
    for (int i = 1; i <= K; i ++) {
        int x = -1, y = -1;
        if (fscanf(fout, "%d %d\n", &x, &y) != 2 ||
            x < 1 || x > N + 1 || y < 1 || y > N + 1 || x == y) {
            judge_exit(0);
        }
        if (m[x] == 0 || m[y] == M) {
            judge_exit(0);
        }
        a[y][++ m[y]] = a[x][m[x] --];
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0);
    }
    for (int i = 1; i <= N + 1; i ++) {
        if (m[i] != 0 && m[i] != M) {
            judge_exit(0);
        }
        for (int j = 1; j <= m[i]; j ++) {
            if (a[i][j] != a[i][1]) {
                judge_exit(0);
            }
        }
    }
    judge_exit(1);
    return 0;
}