// int ansK = 0, ansL = 0;

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
int full_score = 1;
char buf[1 << 20];
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 1000000 + 5;
int N, a[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }

    fout = fopen("output.txt", "r");
    int K = 0, L = 0;
    if (fscanf(fout, "%d%d", &K, &L) != 2 || 
        K != ansK || L != ansL) {
        judge_exit(0);
    }
    for (int i = 1; i <= K; i ++) {
        int x = 0, xp = 0, y, yp;
        for (int j = 1; j <= L; j ++) {
            if (fscanf(fout, "%d", &yp) != 1 || 
                yp < 1 || yp > N || !(y = a[yp]) || xp >= yp || x >= y) {
                judge_exit(0);
            }
            x = y, xp = yp, a[yp] = 0;
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0);
    }
    judge_exit(full_score);
    return 0;
}