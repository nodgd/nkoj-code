#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.10lf\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 300000 + 5;

int N, K, M;
char s[MAX_N << 1];
int rta, rtb;
struct TreapNode {
    int ls, rs, sz, up;
} p[MAX_N << 1];

void split(int i, int &j1, int &j2, int pos) {
    if (!i) return j1 = j2 = 0, (void)0;
    int rk = p[p[i].ls].sz + 1;
    if (rk <= pos)  {
        p[j1 = i].sz = pos;
        split(p[i].rs, p[i].rs, j2, pos - rk);
    } else {
        p[j2 = i].sz -= pos;
        split(p[i].ls, j1, p[i].ls, pos);
    }
}
int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (p[i].up < p[j].up) {
        p[i].sz += p[j].sz;
        p[i].rs = merge(p[i].rs, j);
        return i;
    } else {
        p[j].sz += p[i].sz;
        p[j].ls = merge(i, p[j].ls);
        return j;
    }
}
void build(int &rt, int l, int r) {
    rt = 0;
    for (int i = l; i <= r; i ++) {
        p[i].up = rand() << 15 | rand();
        p[i].sz = 1;
        rt = merge(rt, i);
    }
}
void dump(int i, char b[]) {
    int lsz = p[p[i].ls].sz;
    if (p[i].ls) dump(p[i].ls, b);
    b[lsz + 1] = s[i];
    if (p[i].rs) dump(p[i].rs, b + lsz + 1);
}

void debug(int i) {
    if (!i) return;
    debug(p[i].ls);
    printf("%d,", i);
    debug(p[i].rs);
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &K);
    build(rta, 1, N);
    build(rtb, N + 1, N + N);

    if (fscanf(fout, "%d", &M) != 1 || M < 0 || M > N * 2) {
        quitf(0, "line 1: read T failed");
    }
    for (int i = 1; i <= M; i ++) {
        int pa = 0, pb = 0, x, y;
        if (fscanf(fout, "%d%d", &pa, &pb) != 2) {
            quitf(0, "read pa,pb failed");
        }
        split(rta, x, rta, pa - 1);
        rta = merge(rta, x);
        split(rtb, y, rtb, pb - 1);
        rtb = merge(rtb, y);

        split(rta, x = 0, rta, K);
        split(rtb, y = 0, rtb, K);
        rta = merge(y, rta);
        rtb = merge(x, rtb);

        split(rta, rta, x, N - pa + 1);
        rta = merge(x, rta);
        split(rtb, rtb, y, N - pb + 1);
        rtb = merge(y, rtb);
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    fscanf(fin, "%s", s + 1);
    fscanf(fin, "%s", s + 1 + N);
    dump(rta, buf);
    for (int i = 1; i <= N; i ++) {
        if (buf[i] < '0' || buf[i] > '1' || buf[i] != buf[1]) {
            quitf(0, "wrong answer");
        }
    }
    quitf(M <= N ? 1 : 0.4, "ok");
    return 0;
}