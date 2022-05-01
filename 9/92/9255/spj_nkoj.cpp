#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1000000 + 5;
int N;
struct Pad {
    int x, y, t, i, go[4];
    inline bool operator < (const Pad &p) const {
        return x < p.x || x == p.x && y < p.y;
    }
} pad[MAX_N];
int ans[MAX_N];
int X, Y, vx[MAX_N], vy[MAX_N], xlast, ylast[MAX_N];
int fath[MAX_N], deg[MAX_N], cnt[MAX_N][4];

void init_go() {
    sort(pad + 1, pad + 1 + N);
    for (int i = 1; i <= N; i ++) {
        vx[i] = pad[i].x;
        vy[i] = pad[i].y;
    }
    sort(vx + 1, vx + 1 + N);
    sort(vy + 1, vy + 1 + N);
    X = unique(vx + 1, vx + 1 + N) - vx - 1;
    Y = unique(vy + 1, vy + 1 + N) - vy - 1;
    for (int i = 1; i <= N; i ++) {
        pad[i].x = lower_bound(vx + 1, vx + 1 + X, pad[i].x) - vx;
        pad[i].y = lower_bound(vy + 1, vy + 1 + Y, pad[i].y) - vy;
    }
    for (int i = 1; i <= N; i ++) {
        if (pad[i].x != pad[i - 1].x) xlast = 0;
        int j = xlast;
        pad[i].go[3] = j;
        if (j) pad[j].go[1] = i;
        xlast = i;
        j = ylast[pad[i].y];
        pad[i].go[2] = j;
        if (j) pad[j].go[0] = i;
        ylast[pad[i].y] = i;
    }
}
int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error\n"); 
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d%d%s", &pad[i].x, &pad[i].y, buf);
        pad[i].t = buf[0] == '/';
        pad[i].i = i;
    }
    fclose(fin);

    init_go();
    for (int i = 1; i <= N * 2 + 1; i ++) {
        fath[i] = i;
    }
    auto get_node = [] (int i, int d) {
        if (!i) return 1;
        return i << 1 | d - pad[i].t >> 1 & 1;
    };
    for (int i = 1; i <= N; i ++) {
        for (int d = 0; d < 4; d ++) {
            int x = get_node(i, d);
            int y = get_node(pad[i].go[d], d ^ 2);
            // printf("merge: x=%d,y=%d\n", x, y);
            x = get_fath(x), y = get_fath(y);
            if (x > y) swap(x, y);
            fath[y] = x;
        }
    }
    for (int i = 1; i <= N; i ++) {
        int x = get_fath(i << 1);
        int y = get_fath(i << 1 | 1);
        if (x > y) swap(x, y);
        // printf("edge: x=%d,y=%d\n", x, y);
        deg[x] ++, deg[y] ++;
    }
    int ok = 1;
    for (int i = 2; i <= N * 2 + 1 && ok; i ++) {
        if (fath[i] == i && (deg[i] & 7)) {
            ok = 0;
        }
    }
    if (!ok) {
        if (fscanf(fout, "%d", &ok) != 1 || ok != -1) {
            judge_exit(0, "wrong answer, expect '-1'");
        }
    } else {
        for (int i = 1, c; i <= N; i ++) {
            if (fscanf(fout, "%d", &c) != 1) {
                sprintf(buf, "invalid output, color[%d] not found", i);
                judge_exit(0, buf);
            }
            if (c < 1 || c > 4) {
                sprintf(buf, "wrong answer, expect color[%d] in range [1, 4]", i);
                judge_exit(0, buf);
            }
            ans[i] = c;
        }
        for (int i = 1; i <= N; i ++) {
            int x = get_fath(i << 1);
            int y = get_fath(i << 1 | 1);
            int c = ans[pad[i].i];
            // printf("x=%d,y=%d=%d,c=%d\n", x, y, c);
            cnt[x][c - 1] ++;
            cnt[y][c - 1] ++;
        }
        for (int i = 2; i <= N * 2 + 1; i ++) {
            if (fath[i] == i) {
                int *ci = cnt[i];
                // printf("i=%d, ci=%d,%d,%d,%d\n", i, ci[0], ci[1], ci[2], ci[3]);
                sort(ci, ci + 4);
                if (ci[0] != ci[3]) {
                    sprintf(buf, "wrong answer, one cycle's cnt[1~4] = %d,%d,%d,%d\n", 
                        ci[0], ci[1], ci[2], ci[3]
                    );
                    judge_exit(0, buf);
                }
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}