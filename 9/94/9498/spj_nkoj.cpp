#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1000000 + 5;

int N, K;
int c[MAX_N];
char s[MAX_N];

int get_pos(int k) {
    int i = 0;
    for (int j = 1 << 19; j >= 1; j >>= 1) {
        if (i + j <= N && c[i + j] < k) {
            i += j, k -= c[i];
        }
    }
    return i + 1;
}
void modify(int i) {
    for (; i <= N; i += i & -i) {
        c[i] --;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d", &N);
    fscanf(fin, "%s", s + 1);
    fclose(fin);
    for (int i = N; i >= 1; i --) {
        c[i] = i & -i;
    }

    if (fscanf(fout, "%d", &K) != 1 || K * 2 > N || K * 3 < N) {
        judge_exit(0, "K error");
    }
    int N_ = N;
    for (int i = 1; i <= K; i ++) {
        int x = -1, y = -1;
        if (fscanf(fout, "%d%d", &x, &y) != 2) {
            judge_exit(0, "read x,y error");
        }
        if (y < 2 || y > 3) {
            judge_exit(0, "y error");
        }
        if (x < 1 || x + y - 1 > N_) {
            judge_exit(0, "x error");
        }
        int p[5] = {};
        for (int j = 0; j < y; j ++) {
            p[j] = get_pos(x + j);
        }
        for (int j = 1; j < y; j ++) {
            if (s[p[0]] != s[p[j]]) {
                judge_exit(0, "color not unique");
            }
        }
        for (int j = 0; j < y; j ++) {
            modify(p[j]);
        }
        N_ -= y;
    }
    if (N_) {
        judge_exit(0, "not clear");
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}