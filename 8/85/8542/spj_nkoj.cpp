#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N], b[MAX_N];
char c[MAX_N];
int v[MAX_N][2];

int main() {
    fin = fopen("input.txt", "r");
    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d%d", &a[i], &b[i]);
    }
    fclose(fin);

    fout = fopen("output.txt", "r");
    fscanf(fout, "%s", c + 1);
    fclose(fout);
    if (strlen(c + 1) != M) {
        judge_exit(0);
    }
    for (int i = 1; i <= M; i ++) {
        if (c[i] < '0' || c[i] > '1') {
            judge_exit(0);
        }
    }
    for (int i = 1; i <= M; i ++) {
        int ci = c[i] - '0';
        if (a[i] <= b[i]) {
            v[a[i]][ci] ++;
            v[b[i] + 1][ci] --;
        } else {
            v[1][ci] ++;
            v[b[i] + 1][ci] --;
            v[a[i]][ci] ++;
        }
    }
    for (int i = 1; i <= N; i ++) {
        v[i][0] += v[i - 1][0];
        v[i][1] += v[i - 1][1];
        if (!v[i][0] || !v[i][1]) {
            judge_exit(0);
        }
    }
    judge_exit(1);
    return 0;
}