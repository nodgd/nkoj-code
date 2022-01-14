#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 2000 + 5;
int T, N, K;
char a[MAX_N], b[MAX_N], ch;
int A, B, pa[MAX_N], pb[MAX_N];
int M;


int check() {
    A = B = 0;
    for (int i = 1; i <= N; i ++) {
        a[i] == '0' ? pa[A] ++ : A ++;
        b[i] == '0' ? pb[B] ++ : B ++;
    }
    if (A != B) return 0;
    if (K == 0 || K > A) {
        for (int i = 1; i <= N; i ++) {
            if (a[i] != b[i]) return 0;
        }
        return 1;
    } else if (K == A) {
        int al, ar, bl, br;
        for (al = 1; al <= N && a[al] == '0'; al ++);
        for (ar = N; ar >= 1 && a[ar] == '0'; ar --);
        for (bl = 1; bl <= N && b[bl] == '0'; bl ++);
        for (br = N; br >= 1 && b[br] == '0'; br --);
        if (ar - al != br - bl) return 0;
        int t0 = 1, t1 = 1;
        for (int i = 0; i <= ar - al; i ++) {
            t0 &= a[al + i] == b[bl + i];
            t1 &= a[al + i] == b[br - i];
        }
        return t0 || t1;
    } else if (K & 1) {
        return 1;
    } else {
        for (int i = 2; i <= A; i ++) {
            pa[i & 1] += pa[i];
            pb[i & 1] += pb[i];
        }
        if (pa[0] != pb[0] || pa[1] != pb[1]) return 0;
        return 1;
    }
}
void clear() {
    for (int i = 0; i <= N; i ++) pa[i] = pb[i] = 0;
    for (int i = 0; i <= N; i ++) a[i] = b[i] = 0;
    A = B = N = K = M = 0;
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    // fans = fopen(argv[3], "r")
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    if (!fin || !fout) judge_exit(0, "file error");
    fscanf(fin, "%d", &T);
    for (int t = 1; t <= T; t ++) {
        fscanf(fin, "%d%d", &N, &K);
        fscanf(fin, "%s", a + 1);
        fscanf(fin, "%s", b + 1);
        int ans = check();
        if (fscanf(fout, "%d", &M) != 1) {
            sprintf(buf, "case %d: read m error", t);
            judge_exit(0, buf);
        }
        if (ans == 0) {
            if (M != -1) {
                sprintf(buf, "case %d: expect -1", t);
                judge_exit(0, buf);
            }
        } else {
            if (M < 0 || M > N * 4) {
                sprintf(buf, "case %d: m out of range", t);
                judge_exit(0, buf);
            }
            for (int i = 1; i <= M; i ++) {
                int l, r;
                if (fscanf(fout, "%d%d", &l, &r) != 2) {
                    sprintf(buf, "case %d: read l,r error", t);
                    judge_exit(0, buf);
                }
                if (l < 1 || l > r || r > N) {
                    sprintf(buf, "case %d: l,r out of range", t);
                    judge_exit(0, buf);
                }
                int c = 0;
                for (int i = l; i <= r; i ++) {
                    c += a[i] == '1';
                }
                if (c != K) {
                    sprintf(buf, "case %d: a[l~r] count('1')=%d, buf K=%d", t, c, K);
                    judge_exit(0, buf);
                }
                reverse(a + l, a + r + 1);
            }
            if (strncmp(a + 1, b + 1, N) != 0) {
                sprintf(buf, "case %d: after operation a[1~n] != b[1~n]", t);
                judge_exit(0, buf);
            }
        }
        clear();
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}