#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.2lf\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, fin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}


const int MAX_N = 200000 + 5;

int T, N;
int a[MAX_N], b[MAX_N];
int trs[MAX_N], trb[MAX_N];
int dfn[MAX_N][2], dfn_;


void dfs(int u) {
    dfn[u][0] = ++ dfn_;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs(v);
    }
    dfn[u][1] = dfn_;
}
bool is_anc(int x, int y) {
    return dfn[x][0] <= dfn[y][0] && dfn[y][0] <= dfn[x][1];
}
int solve() {
    dfn_ = 0;
    dfs(trs[0]);
    for (int i = 1; i <= N; i ++) {
        if (b[i]) continue;
        int j = i, k = i;
        do {
            if (dfn[k][0] < dfn[j][0]) k = j;
            b[j] = 1;
        } while ((j = a[j]) != i);
        do {
            if (!is_anc(j, k)) return 0;
        } while ((j = a[j]) != i);
    }
    return 1;
}
int check() {
    for (int i = 1, t; i <= N; i ++) {
        if (!is_anc(i, b[i])) return 0;
        t = a[i], a[i] = a[b[i]], a[b[i]] = t;
    }
    for (int i = 1; i <= N; i ++) {
        if (a[i] != i) return 0;
    }
    return 1;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    int scheme = 1;
    T = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        N = read_int();

        for (int i = 1; i <= N; i ++) {
            a[i] = read_int();
            trs[i] = 0, trb[i] = 0, b[i] = 0;
        }
        for (int i = 1, j; i <= N; i ++) {
            j = read_int();
            trb[i] = trs[j], trs[j] = i;
        }
        int Ans = solve();
        if (!Ans) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "NO")) {
                sprintf(buf, "tid=%d, wrong answer, expect NO");
                quitf(0, buf);
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "YES")) {
                sprintf(buf, "tid=%d, wrong answer, expect YES");
                quitf(0, buf);
            }
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%d", &b[i]) != 1 || b[i] < 1 || b[i] > N) {
                    sprintf(buf, "tid=%d, invalid output, read b[i]", tid);
                    quitf(0, buf);
                }
            }
            if (scheme) scheme = check();
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    if (scheme) {
        quitf(1, "ok");
    } else {
        quitf(0.2, "ok (only YES/NO)");
    }
    return 0;
}