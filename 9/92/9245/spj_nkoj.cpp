#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 100000 + 15;

int N, M_, M, K;
int a[MAX_N];
set<int> op[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0, "file error");

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
        if (a[i] != i) M_ = 2;
    }
    fclose(fin);

    if (fscanf(fout, "%d%d", &M, &K) != 2 || 
        M != M_ || K < 0 || K > 1e6) {
        judge_exit(0, "m,k wrong answer");
    }
    for (int i = N + 1; i <= N + M; i ++) {
        a[i] = i;
    }
    for (int i = 1; i <= K; i ++) {
        int x, y;
        if (fscanf(fout, "%d%d", &x, &y) != 2 ||
            x < 1 || x > N + M || y < 1 || y > N + M || x == y || 
            x <= N && y <= N || op[x].count(y)) {
            judge_exit(0, "option wrong answer");
        }
        swap(a[x], a[y]);
        op[x].insert(y), op[y].insert(x);
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    for (int i = 1; i <= N + M; i ++) {
        if (a[i] != i) {
            judge_exit(0, "final wrong answer");
        }
    }
    judge_exit(1, "ok");
    return 0;
}