#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 501 + 5;

int N, K;
long long a[MAX_N][MAX_N];

int main() {
    FILE *fin = fopen("input.txt", "r");
    FILE *fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0);
    }
    
    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            fscanf(fin, "%lld", &a[i][j]);
        }
    }
    fclose(fin);

    if (fscanf(fout, "%d", &K) != 1 || K < 0 || K > 1000) {
        judge_exit(0);
    }
    for (int k = 1; k <= K; k ++) {
        int x, y, t;
        if (fscanf(fout, "%d%d%d", &x, &y, &t) != 3 ||
            x < 1 || x > N || y < 1 || y > N || t < -1e9 || t > 1e9) {
            judge_exit(0);
        }
        for (int i = 1; i <= N; i ++) {
            a[x][i] += t;
            a[i][y] -= t;
        }
    }
    fclose(fout);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (a[i][j] < 0) {
                judge_exit(0);
            }
        }
    }
    judge_exit(1);
    return 0;
}