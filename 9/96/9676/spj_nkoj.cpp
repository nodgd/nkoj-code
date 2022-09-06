#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 300 + 5;

int N, M;
int b[MAX_N][MAX_N];
char vis[MAX_N * MAX_N];

inline int gcd(int x, int y) {
    for (int t; y; t = x, x = y, y = t % x);
    return x;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0);

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (fscanf(fout, "%d", &b[i][j]) != 1) judge_exit(0);
            if (b[i][j] < 1 || b[i][j] > N * M) judge_exit(0);
            if (vis[b[i][j]]) judge_exit(0);
            vis[b[i][j]] = 1;
        }
    }
    if (1) {
        int x, y, a;
        fscanf(fin, "%d%d%d", &x, &y, &a);
        if (b[x][y] != a) judge_exit(0);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (i < N && gcd(b[i][j], b[i + 1][j]) != 1) judge_exit(0);
            if (j < M && gcd(b[i][j], b[i][j + 1]) != 1) judge_exit(0);
        }
    }
    if (fscanf(fout, "%s", buf) == 1) judge_exit(0);
    judge_exit(1);
    return 0;
}