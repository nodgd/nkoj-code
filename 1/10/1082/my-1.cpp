#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

const int MAX_N = 20 + 5;
const int MAX_LENGTH = 20 + 5;
const int MAX_USE = 2;

int N;
char word[MAX_N][MAX_LENGTH];
int len[MAX_N];
int cover[MAX_N][MAX_N];
char start[2];
int ans;
int used[MAX_N];

void dfs(int i, int l) {
    ans = ans < l ? l : ans;
    for (int j = 1; j <= N; j ++) {
        if (used[j] < MAX_USE && cover[i][j] != -1) {
            used[j] ++;
            dfs(j, l + len[j] - cover[i][j]);
            used[j] --;
        }
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", word[i]);
        len[i] = strlen(word[i]);
    }
    scanf("%s", start);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            cover[i][j] = -1;
            for (int c = 1; c < len[i] && c < len[j]; c ++) {
                if (strncmp(word[i] + len[i] - c, word[j], c) == 0) {
                    cover[i][j] = c;
                    break;
                }
            }
        }
    }
    ans = 0;
    for (int i = 1; i <= N; i ++) {
        if (word[i][0] == start[0]) {
            used[i] ++;
            dfs(i, len[i]);
            used[i] --;
        }
    }
    printf("%d\n", ans);
    return 0;
}