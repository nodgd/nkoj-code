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

const int MAX_N = 1 << 16 | 5;
int T, N, K;
int vis[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0);
    }
    
    fscanf(fin, "%d", &T);
    for (int t = 1; t <= T; t ++) {
        fscanf(fin, "%d%d", &N, &K);
        int x, y, s = 0;
        if (N == 4 && K == 3) {
            if (fscanf(fout, "%d", &x) != 1 || x != -1) {
                judge_exit(0);
            }
        } else {
            for (int i = 0; i < N >> 1; i ++) {
                if (fscanf(fout, "%d%d", &x, &y) != 2 ||
                    x < 0 || x >= N || y < 0 || y > N ||
                    x == y || vis[x] == t || vis[y] == t) {
                    judge_exit(0);
                }
                s += x & y;
                vis[x] = vis[y] = t;
            }
            if (s != K) {
                judge_exit(0);
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0);
    }
    judge_exit(1);
    return 0;
}