#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

typedef unsigned long long u64;
const int MAX_N = 100 + 5;

int N, M;
char a[MAX_N][MAX_N], b[MAX_N][MAX_N];
struct Bitset {
    u64 s[5];
    int x, y;
    void init(int x_, int y_) {
        x = x_, y = y_;
        for (int j = 0; j < 5; j ++) s[j] = 0;
    }
    void set(int i) {
        for (int j = 0; j < 5; j ++, i -= 64) {
            if (i < 64) {
                s[j] |= 1ull << i;
                break;
            }
        }
    }
    int get(int i) {
        for (int j = 0; j < 5; j ++, i -= 64) {
            if (i < 64) {
                return s[j] >> i & 1;
            }
        }
        return 2;
    }
    bool operator < (const Bitset &b) const {
        for (int j = 0; j < 5; j ++) {
            if (s[j] != b.s[j]) {
                return s[j] < b.s[j];
            }
        }
        return x < b.x || x == b.x && y < b.y;
    }
    bool operator == (const Bitset &b) const {
        return s[0] == b.s[0] && s[1] == b.s[1] && s[2] == b.s[2] && s[3] == b.s[3];
    }
} c[MAX_N * MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%s", a[i] + 1);
    }
    fclose(fin);
    
    if (fscanf(fout, "%d", &M) != 1 || M != N + (N >> 1)) {
        judge_exit(0, "wrong answer M");
    }
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%s", b[i] + 1) != 1 || strlen(b[i] + 1) != N) {
            sprintf(buf, "invalid line %d", i);
            judge_exit(0, buf);
        }
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "extra output");
    }
    fclose(fout);

    int m = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (a[i][j] == '#') {
                if (b[i][j] != '#') {
                    sprintf(buf, "invalid (%d,%d): expect '#'", i, j);
                    judge_exit(0, buf);
                }
            } else {
                if (b[i][j] == 'X') {
                    m ++;
                } else if (b[i][j] != '.') {
                    sprintf(buf, "invalid (%d,%d): expect '.' or 'X'", i, j);
                    judge_exit(0, buf);
                }
            }
        }
    }
    if (m != M) {
        sprintf(buf, "M=%d but found %d 'X'", M, m);
        judge_exit(0, buf);
    }
    fclose(fout);

    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            c[(i - 1) * N + j].init(i, j);
        }
    }
    m = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (b[i][j] == 'X') {
                m ++;
                for (int k = 1; k <= N; k ++) {
                    c[(i - 1) * N + k].set(m);
                    c[(k - 1) * N + j].set(m);
                }
            }
        }
    }
    for (int i = 1; i <= N * N; i ++) {
        printf("c[%2d,%2d]=", c[i].x, c[i].y);
        for (int j = 1; j <= M; j ++) {
            printf("%d", c[i].get(j));
        }
        printf("\n");
    }
    sort(c + 1, c + 1 + N * N);
    for (int i = 2; i <= N * N; i ++) {
        if (c[i - 1] == c[i]) {
            sprintf(buf, "wrong answer: same set at (%d,%d) (%d,%d)", c[i - 1].x, c[i - 1].y, c[i].x, c[i].y);
            judge_exit(0, buf);
        }
    }
    judge_exit(full_score, "ok");
    return 0;
}