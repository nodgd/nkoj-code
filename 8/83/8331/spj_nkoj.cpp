#include <cstdio>
#include <cstdlib>
#include <string>
#include <cmath>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 200000  + 5;
const int MAX_M = 400000 + 5;

struct Point {
    int x, y;
};
bool cmp_by_xy(const Point &a, const Point &b) {
    return a.x < b.x || a.x == b.x && a.y < b.y;
}

int N, Ans;
Point a[MAX_N], b[MAX_N];
int M, ans, fath[MAX_N];
Point c[MAX_M], e[MAX_M];

void solve() {
    for (int i = 0; i < N; i ++) {
        b[i] = a[i];
    }
    sort(b, b + N, cmp_by_xy);
    static int q[MAX_N], qh, qt;
    static char vis[MAX_N];
    const int dx[4] = {-2, 2, 0, 0}, dy[4] = {0, 0, -2, 2};
    q[0] = 0, qh = 0, qt = 1, vis[0] = 1;
    while (qh != qt) {
        int i = q[qh ++];
        for (int d = 0; d < 4; d ++) {
            Point p = (Point) {b[i].x + dx[d], b[i].y + dy[d]};
            int j = lower_bound(b, b + N, p, cmp_by_xy) - b;
            if (j < N && !vis[j] && b[j].x == p.x && b[j].y == p.y) {
                q[qt ++] = j;
                vis[j] = 1;
            }
        }
    }
    Ans = qh == N;
}
int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    fin = fopen("input.txt", "r");
    fscanf(fin, "%s");
    fscanf(fin, "%d", &N);
    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%d%d", &a[i].x, &a[i].y);
    }
    fclose(fin);
    solve();

    fout = fopen("output.txt", "r");
    if (fscanf(fout, "%d\n", &ans) != 1 || ans != Ans) {
        sprintf(buf, "Line 1: expect %d but find %d\n", Ans, ans);
        judge_exit(0, buf);
    }
    if (Ans == 0) {
        judge_exit(1, "ok");
    }
    if (fscanf(fout, "%d\n", &M) != 1 || M < 0 || M > N * 2) {
        sprintf(buf, "Line 2: M: not find or out of range");
        judge_exit(0, buf);
    }
    for (int i = 0; i < N; i ++) {
        fath[i] = i;
    }
    for (int i = 0; i < M; i ++) {
        int u, v, x, y;
        if (fscanf(fout, "%d %d %d %d\n", &u, &v, &x, &y) != 4) {
            sprintf(buf, "Line %d: invalid format", 3 + i);
            judge_exit(0, buf);
        }
        if (u < 0 || u >= N || v < 0 || v >= N) {
            sprintf(buf, "Line %d: u[%d] or v[%d] out of range", 3 + i, i, i);
            judge_exit(0, buf);
        }
        if (abs(a[u].x - a[v].x) + abs(a[u].y - a[v].y) != 2) {
            sprintf(buf, "Line %d: u[%d],v[%d] cannot connect", 3 + i, i, i);
            judge_exit(0, buf);
        }
        if (x < 1 || x > 200001 || y < 1 || y > 200001 || (~x & 1) || (~y & 1)) {
            sprintf(buf, "Line %d: a[%d],b[%d] out of range or not odd", 3 + i, i, i);
            judge_exit(0, buf);
        }
        if (abs(a[u].x - x) + abs(a[u].y - y) != 2 || abs(a[v].x - x) + abs(a[v].y - y) != 2) {
            sprintf(buf, "Line %d: (a[%d],b[%d]) too far from u[%d] or v[%d]", 3 + i, i, i, i, i);
            judge_exit(0, buf);
        }
        if (u > v) swap(u, v);
        e[i] = (Point) {u, v};
        c[i] = (Point) {x, y};
        u = get_fath(u);
        v = get_fath(v);
        if (u > v) swap(u, v);
        fath[v] = u;
    }
    if (fscanf(fout, "%s", buf) == 1) {
        sprintf(buf, "Line %d: extra output", 3 + M);
        judge_exit(0, buf);
    }
    fclose(fout);

    sort(e, e + M, cmp_by_xy);
    sort(c, c + M, cmp_by_xy);
    for (int i = 1; i < M; i ++) {
        if (e[i].x == e[i - 1].x && e[i].y == e[i - 1].y) {
            sprintf(buf, "u[j]=%d,v[j]=%d is connnected more than once", e[i].x, e[i].y);
            judge_exit(0, buf);
        }
    }
    for (int i = 1; i < M; i ++) {
        if (c[i].x == c[i - 1].x && c[i].y == c[i - 1].y) {
            sprintf(buf, "a=%d,b=%d is built more than once", c[i].x, c[i].y);
            judge_exit(0, buf);
        }
    }
    for (int i = 1; i < N; i ++) {
        if (get_fath(i) != 0) {
            sprintf(buf, "unconnected");
            judge_exit(0, buf);
        }
    }
    judge_exit(1, "ok");
    return 0;
}