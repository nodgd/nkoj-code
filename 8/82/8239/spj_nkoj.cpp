#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <ctime>
#include <algorithm>

using namespace std;

char buf[1 << 20];
void judge_exit(double sco, const char* rep) {
    printf("%.3lf\n", sco);
    //printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100 + 5;
const int MAX_T = 5000 + 5;

struct Item {
    int i, j; 
};
struct Line {
    int n;
    Item d[MAX_N];
    void parse(char* s, int len, int I);
};

int N, T;
Line c[MAX_T];
int a[MAX_N];

void read_input() {
    FILE *fin = fopen("input.txt", "r");
    fscanf(fin, "%d", &N);
    fclose(fin);
}
void Line::parse(char* s, int len, int I) {
    static char vis[MAX_N];
    memset(vis, 0, sizeof(vis));
    for (n = 0;; n ++) {
        for (; len > 0 && s[0] == ' '; s ++, len --);
        if (len == 0) break;
        if (sscanf(s, "CMPSWP R%d R%d", &d[n].i, &d[n].j) != 2) {
            sprintf(buf, "Line[%d]: Instruct[%d] syntax error (invalid)", I, n);
            judge_exit(0, buf);
        }
        if (d[n].i == d[n].j || d[n].i < 1 || d[n].i > N || d[n].j < 1 || d[n].j > N) {
            sprintf(buf, "Line[%d]: Instruct[%d] syntax error (i=%d,j=%d)", I, n, d[n].i, d[n].j);
            judge_exit(0, buf);
        }
        if (vis[d[n].i] || vis[d[n].j]) {
            sprintf(buf, "Line[%d]: R%d is mentioned more than once", I, vis[d[n].i] ? d[n].i : d[n].j);
            judge_exit(0, buf);
        }
        vis[d[n].i] = 1;
        vis[d[n].j] = 1;
        int t = sprintf(buf, "CMPSWP R%d R%d", d[n].i, d[n].j);
        if (len < t || strncmp(s, buf, t)) {
            sprintf(buf, "Line[%d]: Instruct[%d] syntax error (unknown)", I, n);
            judge_exit(0, buf);
        }
        s += t, len -= t;
    }
    if (n == 0) {
        sprintf(buf, "Line[%d]: empty", I);
        judge_exit(0, buf);
    }
}
void read_user_output() {
    FILE *fout = fopen("output.txt", "r");
    if (fscanf(fout, "%d\n", &T) != 1) {
        sprintf(buf, "T not found");
        judge_exit(0, buf);
    }
    if (T < 1 || T > 5000) {
        sprintf(buf, "N=%d: T=%d out of range", T);
        judge_exit(0, buf);
    }
    for (int i = 1; i <= T; i ++) {
        static char line[1 << 20];
        if (fscanf(fout, "%[^\n]\n", line) == -1) {
            sprintf(buf, "Line[%d] not found", i);
            judge_exit(0, buf);
        }
        int len = strlen(line);
        if (len < 1 || len > 3000) {
            sprintf(buf, "Line[%d] length=%d out of range", i, len);
            judge_exit(0, buf);
        }
        c[i].parse(line, len, i);
    }
    if (fscanf(fout, "%s", buf) != -1) {
        sprintf(buf, "extra output");
        judge_exit(0, buf);
    }
    fclose(fout);
}
void cmp_swap(int i, int j) {
    if (a[i] > a[j]) {
        swap(a[i], a[j]);
    }
}
void test_once() {
    for (int i = 1; i <= T; i ++) {
        for (int j = 0; j < c[i].n; j ++) {
            cmp_swap(c[i].d[j].i, c[i].d[j].j);
        }
    }
    for (int i = 1; i < N; i ++) {
        if (a[i] > a[i + 1]) {
            sprintf(buf, "sort failed");
            judge_exit(0, buf);
        }
    }
}
void test() {
    srand(time(0));
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    test_once();
    for (int i = 1; i <= N; i ++) {
        a[i] = N + 1 - i;
    }
    test_once();
    for (int k = 1; k <= 100; k ++) {
        for (int i = 1; i <= N; i ++) {
            a[i] = rand();
        }
        test_once();
    }
    for (int k = 1; k <= 100; k ++) {
        for (int i = 1; i <= N; i ++) a[i] = N + 1 - i;
        for (int i = 1; i <= k; i ++) {
            int l = rand() % N + 1;
            int r = rand() % N + 1;
            if (l > r) swap(l, r);
            prev_permutation(a + l, a + r + 1);
        }
        test_once();
    }
}
void judge_score() {
    int t1, t2, t3;
    double sco;
    t1 = N * (N - 1) >> 1;
    t2 = 2 * N - 4;
    for (t3 = 0; 1 << t3 < N; t3 ++);
    t3 = t3 * (t3 + 1) >> 1;
    t3 += N == 91 ? 1 : 0;
    t3 += N == 100 ? 2 : 0;
    if (T > t1) {
        sco = 0;
    } else if (T > t2) {
        sco = 1 + 2.0 / (T - t2);
    } else if (T > t3) {
        sco = 3 + 7.0 * (t2 - T + 1) / (t2 - t3);
    } else {
        sco = 10;
    }
    sco = round(sco * 100) * 0.001;
    sprintf(buf, "accepted, T=%d (t1=%d,t2=%d,t3=%d)", T, t1, t2, t3);
    judge_exit(sco, buf);
}

int main() {
    read_input();
    read_user_output();
    test();
    judge_score();
    return 0;
}