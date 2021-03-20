#include <cstdio>
#include <cstdlib>

using namespace std;

inline int get_min(int a, int b) {
    return a < b ? a : b;
}
inline int get_abs(int a) {
    return a >= 0 ? a : -a;
}
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

int N, M, Lans, L, K;
char vis[1005][1005];

int main () {
    FILE *fin = fopen("input.txt", "r");
    fscanf(fin, "%d%d", &N, &M);
    fclose(fin);

    Lans = 0;
    for (int i = 1; i < N; i ++) Lans += 2 * get_min(i, N - i) * M;
    for (int i = 1; i < M; i ++) Lans += 2 * get_min(i, M - i) * N;
    if (N % 2 == 0 && M % 2 == 0) Lans -= 2;

    FILE *fout = fopen("output.txt", "r");
    if (fscanf(fout, "%d", &L) != 1) judge_exit(0);
    if (L != Lans) judge_exit(0);
    if (fscanf(fout, "%d", &K) != 1) judge_exit(0);
    if (K < 1 || K > N * M) judge_exit(0);
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    if (fscanf(fout, "%d%d", &x1, &y1) != 2) judge_exit(0);
    if (x1 != 1 || y1 != 1) judge_exit(0);
    for (int i = 1; i <= K; i ++) {
        if (fscanf(fout, "%d%d", &x2, &y2) != 2) judge_exit(0);
        if (x2 < 1 || x2 > N || y2 < 1 || y2 > M || vis[x2][y2]) judge_exit(0);
        L -= get_abs(x2 - x1) + get_abs(y2 - y1);
        vis[x1 = x2][y1 = y2] = 1;
    }
    if (L != 0 || x1 != 1 || y1 != 1) judge_exit(0);
    if (fscanf(fout, "%s", vis[0]) != -1) judge_exit(0);
    judge_exit(1);
    return 0;
}