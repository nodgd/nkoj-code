#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

const int MAX_N = 500 + 5;

int N, K, r[MAX_N], c[MAX_N];
char a[MAX_N][MAX_N];

void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}
void dfs(int x, int y) {
    if (a[x][y] != '#') return;
    a[x][y] = '.';
    if (x > 1) dfs(x - 1, y);
    if (x < N) dfs(x + 1, y);
    if (y > 1) dfs(x, y - 1);
    if (y < N) dfs(x, y + 1);
}
int main() {
    FILE *fin = fopen("input.txt", "r");
    if (!fin) judge_exit(0);
    if (fscanf(fin, "%d", &N) != 1) judge_exit(0);
    if (N < 6 || N > 500) judge_exit(0);
    fclose(fin);

    FILE *fout = fopen("output.txt", "r");
    if (!fout) judge_exit(0);
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%s", a[i] + 1) != 1) judge_exit(0);
        if (strlen(a[i] + 1) != N) judge_exit(0);
        for (int j = 1; j <= N; j ++) {
            r[i] += a[i][j] == '#';
            c[j] += a[i][j] == '#';
        }
    }
    fclose(fout);
    for (int i = 1; i <= N; i ++) {
        if (r[i] != 3 || c[i] != 3) judge_exit(0);
        for (int j = 1; j <= N; j ++) {
            if (a[i][j] != '#') continue;
            K ++, dfs(i, j);
        }
    }
    if (K != N) judge_exit(0);
    judge_exit(1);
    return 0;
}