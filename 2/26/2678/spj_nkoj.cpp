#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

const int MAX_N = 1000 + 5;
const int INF32 = 1e9 + 10;

int N, K;
char m[MAX_N][MAX_N];
int dis[MAX_N], vis[MAX_N], cnt[MAX_N];

void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}
int main() {
    FILE *fin = fopen("input.txt", "r");
    fscanf(fin, "%d", &K);
    fclose(fin);

    FILE *fout = fopen("output.txt", "r");
    if (fscanf(fout, "%d", &N) != 1 || N < 1 || N > 1000) judge_exit(0);
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%s", m[i] + 1) != 1) judge_exit(0);
        int k = strlen(m[i] + 1);
        if (k != N) judge_exit(0);
        for (int j = 1; j <= N; j ++) {
            if (m[i][j] != 'Y' && m[i][j] != 'N') judge_exit(0);
        }
        if (m[i][i] !='N') judge_exit(0);
    }
    fclose(fout);

    for (int i = 2; i <= N; i ++) dis[i] = 1e9;
    dis[1] = 0, cnt[1] = 1;
    for (int i = 1; i <= N; i ++) {
        int k = 0, t = 1e9;
        for (int j = 1; j <= N; j ++) {
            if (!vis[j] && t > dis[j]) {
                k = j, t = dis[j];
            }
        }
        vis[k] = 1;
        for (int j = 1; j <= N; j ++) {
            if (m[k][j] == 'Y') {
                if (dis[j] > dis[k] + 1) {
                    dis[j] = dis[k] + 1;
                    cnt[j] = cnt[k];
                } else if (dis[j] == dis[k] + 1) {
                    cnt[j] += cnt[k];
                    if (cnt[j] > INF32) cnt[j] = INF32;
                }
            }
        }
    }
    judge_exit(cnt[2] == K);
    return 0;
}