#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

const int MAX_N = 200000 + 5;
const int MAX_M = 500000 + 5;

int N, M;
struct Edge {
    int x, y, z;
} e[MAX_M];
int ei[MAX_M], fath[MAX_N], siz[MAX_N];
int ans_L, L;
char ans[MAX_M];

bool cmp_by_ez(int i, int j) {
    return e[i].z < e[j].z;
}
int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}
void solve() {
    for (int i = 1; i <= M; i ++) {
        ei[i] = i;
    }
    sort(ei + 1, ei + 1 + M, cmp_by_ez);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        siz[i] = 1;
    }
    int n = 0;
    for (int ii = 1; ii <= M; ii ++) {
        int i = ei[ii];
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x != y) {
            ans_L = e[i].z;
            fath[x] = y;
            n -= siz[x] & 1 ? 0 : siz[x];
            n -= siz[y] & 1 ? 0 : siz[y];
            siz[y] += siz[x];
            n += siz[y] & 1 ? 0 : siz[y];
            if (n == N) {
                break;
            }
        }
    }
    if (n < N) {
        ans_L = -1;
    }
}
bool check_ans_format() {
    if (ans[0]) return false;
    for (int i = 1; i <= M; i ++) {
        if (ans[i] < '0' || ans[i] > '1') {
            return false;
        }
    }
    if (ans[M + 1]) return false;
    return true;
}

int main(int argc, char *argv[]) {
    FILE *fi = fopen(argv[1], "r");
    fscanf(fi, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        fscanf(fi, "%d%d%d", &e[i].x, &e[i].y, &e[i].z);
    }
    fclose(fi);

    solve();

    int full_score = atoi(argv[4]);
    FILE *fo = fopen(argv[2], "r");
    FILE *fs = fopen(argv[5], "w");
    FILE *fr = fopen(argv[6], "w");
    if (fscanf(fo, "%d", &L) != 1) {
        fprintf(fs, "0\n");
        fprintf(fr, "第一行格式错误\n");
        return 0;
    }
    if (L != ans_L) {
        fprintf(fs, "0\n");
        fprintf(fr, "期望答案 %d 但用户答案 %d\n", ans_L, L);
        return 0;
    }
    if (ans_L >= 0) {
        if (fscanf(fo, "%s", ans + 1) != 1 || !check_ans_format()) {
            fprintf(fs, "0\n");
            fprintf(fr, "第二行格式错误\n");
            return 0;
        }
        for (int i = 1; i <= N; i ++) {
            siz[i] = 0;
        }
        for (int i = 1; i <= M; i ++) {
            if (ans[i] == '1') {
                siz[e[i].x] ++;
                siz[e[i].y] ++;
            }
        }
        for (int i = 1; i <= N; i ++) {
            if (~siz[i] & 1) {
                fprintf(fs, "0\n");
                fprintf(fr, "方案错误，节点 %d 度数为 %d\n", i, siz[i]);
                return 0;
            }
        }
    }
    if (fscanf(fo, "%s", ans) != -1 && strlen(ans) > 0) {
        fprintf(fs, "0\n");
        fprintf(fr, "用户输出了多余的内容\n");
        return 0;
    }
    fprintf(fs, "%d\n", full_score);
    fprintf(fr, "正确\n");
    return 0;
}