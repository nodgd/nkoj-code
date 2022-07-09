#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 500 + 5;
const int MAX_N2 = 500 * 500 + 5;
const int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

int N;
int v[MAX_N][MAX_N];
char vis[MAX_N2];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0);
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (fscanf(fout, "%d", &v[i][j]) != 1 ||
                v[i][j] < 1 || v[i][j] > N * N || vis[v[i][j]]) {
                judge_exit(0);
            }
            vis[v[i][j]] = 1;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            int a = 0, b = 0;
            for (int k = 0; k < 8; k ++) {
                int x = i + dx[k], y = j + dy[k];
                if (1 <= x && x <= N && 1 <= y && y <= N) {
                    a += v[x][y] > v[i][j];
                    b += v[x][y] < v[i][j];
                }
            }
            if (a == b) {
                judge_exit(0);
            }
        }
    }
    judge_exit(1);
    return 0;
}