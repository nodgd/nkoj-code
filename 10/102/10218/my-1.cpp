#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 200 + 5;
const int MAX_M = 20000 + 5;
const int MAX_V = 400 + 5;
const int MAX_E = 100000 + 5;
const int INF32 = 1e9;

int N, M;
int a[MAX_N][MAX_N], ac[MAX_N][MAX_N], cnt[MAX_N][MAX_N], op[MAX_M][4];
int S, T, E, Es;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int x, int y, int c) {
    e[E].y = y, e[E].c = c, e[E].next = elast[x], elast[x] = E ++;
    e[E].y = x, e[E].c = 0, e[E].next = elast[y], elast[y] = E ++;
}
int isap(int u, int flow) {
    if (u == T) return flow;
    int flow_now = 0;
    for (int &j = ecur[u], v; j; j = e[j].next) {
        if (e[j].c && dis[u] == dis[v = e[j].y] + 1) {
            int f = isap(v, min(e[j].c, flow - flow_now));
            flow_now += f, e[j].c -= f, e[j ^ 1].c += f;
            if (flow_now == flow || dis[S] >= T) return flow_now;
        }
    }
    if (!-- gap[dis[u]]) dis[S] = T;
    ++ gap[++ dis[u]], ecur[u] = elast[u];
    return flow_now;
}

int main() {
    for (int tid = read_int(); tid --; ) {
        N = read_int();
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                a[i][j] = read_int();
                cnt[i][a[i][j]] ++;
            }
        }
        S = N * 2 + 1, T = S + 1, E = 2;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (!cnt[i][j]) continue;
                add_edge(i, j + N, cnt[i][j]);
            }
        }
        Es = E;
        for (int i = 1; i <= N; i ++) {
            add_edge(S, i, 0);
            add_edge(i + N, T, 0);
        }
        for (int k = 1; k <= N; k ++) {
            for (int j = Es; j < E; j += 2) {
                e[j].c = 1, e[j ^ 1].c = 0;
            }
            for (int i = 1; i <= N; i ++) {
                dis[i] = 2, dis[i + N] = 1;
            }
            dis[S] = 3, dis[T] = 0;
            if ((k * 3) == 3) {
                for (int i = 1; i <= T; i ++) {
                    elast[i] = 0;
                }
                for (int j = 2; j < E; j += 2) {
                    if (!e[j].c) continue;
                    int x = e[j ^ 1].y, y = e[j].y;
                    e[j].next = elast[x], elast[x] = j;
                    e[j ^ 1].next = elast[y], elast[y] = j ^ 1;
                }
            }
            for (int i = 0; i <= T; i ++) {
                ecur[i] = elast[i], gap[i] = 0;
            }
            gap[0] = gap[3] = 1, gap[1] = gap[2] = N;
            for (; dis[S] < T; isap(S, INF32));
            for (int j = 2; j < Es; j += 2) {
                if (!e[j ^ 1].c) continue;
                int x = e[j ^ 1].y, y = e[j].y - N;
                e[j ^ 1].c = 0, cnt[x][y] --, ac[x][k] = y;
            }
        }
        for (int i = 1; i <= T; i ++) {
            elast[i] = 0;
        }
        M = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j < i; j ++) {
                if (ac[i][j] == ac[j][i]) continue;
                int x = 1, y = 1;
                for (; x <= N && a[i][x] != ac[i][j]; x ++);
                for (; y <= N && a[j][y] != ac[j][i]; y ++);
                a[i][x] = 0, a[j][y] = 0;
                M ++;
                op[M][0] = i, op[M][1] = x;
                op[M][2] = j, op[M][3] = y;
            }
        }
        write_int(M), write_char('\n');
        for (int i = 1; i <= M; i ++) {
            for (int j = 0; j < 4; j ++) {
                write_int(op[i][j]), write_char(j < 3 ? ' ' : '\n');
            }
        }
    }
    write_flush();
    return 0;
}