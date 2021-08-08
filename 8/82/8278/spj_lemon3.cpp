#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <ctime>
#include <algorithm>

using namespace std;

FILE *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 19 + 5;
const int MAX_2N = 1 << 19 | 5;

int N, M0, M, K, T;
int e0[MAX_N], e[MAX_N];
int d[MAX_N], p[MAX_N], ed[MAX_N];
char f[MAX_2N];
int c[MAX_N], flag;

void dfs(int i, int ci) {
    c[i] = ci;
    for (int j = 0; j < N && flag; j ++) {
        if (ed[i] >> j & 1) {
            if (ci == c[j]) flag = 0; 
            if (!c[j]) dfs(j, 5 - ci);
        }
    }
}
bool cmp_by_d(int i, int j) {
    return d[i] < d[j];
}
bool check_color() {
    for (int i = 0; i < N; i ++) {
        d[i] = 0, p[i] = i;
        for (int j = 0; j < N; j ++) {
            d[i] += e[i] >> j & 1;
        }
    }
    sort(p, p + N, cmp_by_d);
    for (int i = 0; i < N; i ++) {
        ed[i] = 0;
        for (int j = 0; j < N; j ++) {
            if (e[p[i]] >> p[j] & 1) {
                ed[i] |= 1 << j;
            }
        }
    }
    f[0] = 1;
    for (int s = 1, i = 0; s < 1 << N; s ++)  {
        i += ~s >> i & 1;
        f[s] = f[s ^ 1 << i] && (ed[i] & (s ^ 1 << i)) == 0;
    }
    int cnt = 0, k;
    for (int s1 = 1 << N - 1; s1 < 1 << N && cnt <= K; s1 ++) {
        if (!f[s1]) continue;
        for (int i = 0; i < N; i ++) {
            c[i] = s1 >> i & 1;
        }
        k = 0, flag = 1;
        for (int i = 0; i < N && flag; i ++) {
            if (c[i]) continue;
            k ++, dfs(i, 2);
        }
        if (flag) {
            cnt += 1 << k - (k > 0);
            // printf("    s1=%x, cnt=%d, flag=%d, k=%d\n", s1, cnt, flag, k);
        }
    }
    // printf("K=%d cnt=%d\n", K, cnt);
    return cnt == K;
}
int main(int argc, char* argv[]) {
    fout = fopen(argv[2], "r");
    int full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    if (fscanf(fout, "%d%d", &N, &M0) != 2 || N < 1 || N > 19 || M0 < 0 || M0 > N * (N - 1) / 2) {
        sprintf(buf, "graph[%d] N,M0 error", 0);
        judge_exit(0, buf);
    }
    for (int i = 1; i <= M0; i ++) {
        int x, y;
        if (fscanf(fout, "%d%d", &x, &y) != 2 || x < 1 || x > N || y < 1 || y > N || x == y || (e0[x - 1] >> y - 1 & 1)) {
            sprintf(buf, "graph[%d] edge[%d] error", 0, i);
            judge_exit(0, buf);
        }
        e0[x - 1] |= 1 << y - 1;
        e0[y - 1] |= 1 << x - 1;
    }
    for (K = 1; K <= 500; K ++) {
        if (fscanf(fout, "%d", &M) != 1 || M < 0 || M > 17 || M0 + M > N * (N - 1) / 2) {
            sprintf(buf, "graph[%d] M error", K);
            judge_exit(T * full_score / 500, buf);
        }
        for (int i = 0; i < N; i ++) {
            e[i] = e0[i];
        }
        for (int i = 1; i <= M; i ++) {
            int x, y;
            if (fscanf(fout, "%d%d", &x, &y) != 2 || x < 1 || x > N || y < 1 || y > N || x == y || (e[x - 1] >> y - 1 & 1)) {
                sprintf(buf, "graph[%d] edge[%d] error", K, i);
                judge_exit(T * full_score / 500, buf);
            }
            e[x - 1] |= 1 << y - 1;
            e[y - 1] |= 1 << x - 1;
        }
        T += check_color();
    }
    // fprintf(stderr, "clock=%d\n", clock());
    if (1) {
        sprintf(buf, "ok, %d graph(s) are accepted", T);
        judge_exit(T * full_score / 500, buf);
    }
    return 0;
}