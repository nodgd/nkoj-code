// int ans = 1;

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

using namespace std;

const int MAX_N = 1000 + 5;

int N;
char a[MAX_N][MAX_N], b[MAX_N];
int full_score = 1;
FILE *fin, *fout;

void judge_exit(int sco, const char *rep) {
    printf("%d\n", sco);
    exit(0);
}
void modify(int x, int y) {
    static const int t = '#' ^ '.';
    a[x][y] ^= t;
    if (x > 0) a[x - 1][y] ^= t;
    if (y > 0) a[x][y - 1] ^= t;
    if (x + 1 < N) a[x + 1][y] ^= t;
    if (y + 1 < N) a[x][y + 1] ^= t;
}
int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    
    fscanf(fin, "%d", &N);
    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%s", a[i]);
    }
    if (ans == 0) {
        if (fscanf(fout, "%[^\n]", b) != 1 || string(b) != string("No solution")) {
            judge_exit(0, "expect 'No solution' but wrong answer");
        }
        if (fscanf(fout, "%s", b) == 1) {
            judge_exit(0, "extra output");
        }
        judge_exit(full_score, "ok, 'No solution'");
    }

    for (int i = 0; i < N; i ++) {
        if (fscanf(fout, "%s", b) != 1 || strlen(b) != N) {
            string rep = "format error line " + to_string(i);
            judge_exit(0, rep.c_str());
        }
        for (int j = 0; j < N; j ++) {
            if (b[j] == '#') {
                modify(i, j);
            }
        }
    }
    if (fscanf(fout, "%s", b) == 1) {
        judge_exit(0, "extra output");
    }

    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            if (a[i][j] == '#') {
                string rep = "wrong at res[" + to_string(i) + "][" + to_string(j) + "]";
                judge_exit(0, rep.c_str());
            }
        }
    }
    judge_exit(full_score, "ok, accepted");
    return 0;
}