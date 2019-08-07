#include <cstdio>

using namespace std;

const int MAX_N = 13 + 5;

int N;
int pos[MAX_N];
int ans_cnt;

void dfs(int i, int vis1, int vis2, int vis3) {
    if (i >= N) {
        if (ans_cnt < 3) {
            for (int j = 0; j < N; j ++) {
                printf("%d%c", pos[j] + 1, j + 1 < N ? ' ' : '\n');
            }
        }
        ans_cnt ++;
        return;
    }
    for (int j = 0; j < N; j ++) {
        if ((~vis1 >> j & 1) && (~vis2 >> i + j & 1) && (~vis3 >> i + N - 1 - j & 1)) {
            pos[i] = j;
            dfs(i + 1, vis1 | 1 << j, vis2 | 1 << i + j, vis3 | 1 << i + N - 1 - j);
        }
    }
}

int main() {
    scanf("%d", &N);
    ans_cnt = 0;
    dfs(0, 0, 0, 0);
    printf("%d\n", ans_cnt);
    return 0;
}