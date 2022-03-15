#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char *rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 30000 + 5;
int N, L;
struct Segment {
    int l, r, c;
} a[MAX_N];
int B, b[MAX_N << 1], bc[MAX_N << 1];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error\n");
    }
    
    fscanf(fin, "%d%d", &N, &L);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d%d%d", &a[i].l, &a[i].r, &a[i].c);
        b[++ B] = a[i].l, b[++ B] = ++ a[i].r;
    }
    fclose(fin);

    for (int i = 1, c; i <= N; i ++) {
        if (fscanf(fout, "%d", &c) != 1 || c < -1 || c > 1) {
            sprintf(buf, "format error i=%d", i);
            judge_exit(0, buf);
        }
        if (a[i].c != -1 && a[i].c != c) {
            sprintf(buf, "invalid i=%d,c=%d\n", i, c);
            judge_exit(0, buf);
        }
        a[i].c = c;
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }

    sort(b + 1, b + 1 + B);
    B = unique(b + 1, b + 1 + B) - b - 1;
    for (int i = 1; i <= N; i ++) {
        int l = lower_bound(b + 1, b + 1 + B, a[i].l) - b;
        int r = lower_bound(b + 1, b + 1 + B, a[i].r) - b;
        int c = a[i].c == 1 ? 1 : -1;
        bc[l] += c, bc[r] -= c;
    }
    for (int i = 1; i <= B; i ++) {
        bc[i] += bc[i - 1];
        if (bc[i] < -1 || bc[i] > 1) {
            sprintf(buf, "wrong answer [%d,%d]=%d\n", b[i], b[i + 1] - 1, bc[i]);
            judge_exit(0, buf);
        }
    }
    judge_exit(1, "ok");
    return 0;
}