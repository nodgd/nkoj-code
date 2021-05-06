#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

const int MAX_N = 200000 + 5;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];

void judge_exit(int sco, const char *rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

int N, M, P, S;
struct Edge {
    int x, y;
    bool operator < (const Edge &b) const {
        return x < b.x || x == b.x && y < b.y;
    } 
} e[MAX_N];
int color[MAX_N];

bool edge_exists(int x, int y) {
    Edge t;
    if (x > y) swap(x, y);
    t.x = x, t.y = y;
    int i = lower_bound(e + 1, e + 1 + M, t) - e;
    return 1 <= i && i <= M && e[i].x == x && e[i].y == y;
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d%d", &e[i].x, &e[i].y);
        if (e[i].x > e[i].y) swap(e[i].x, e[i].y);
    }
    sort(e + 1, e + 1 + M);
    fclose(fin);

    if (fscanf(fout, "%d%d", &P, &S) != 2 || 
        P < 1 || P > N || S < 0 || S > N || P + S + S != N) {
        judge_exit(0, "line 1 error");
    }
    for (int i = 1, x = 0, y; i <= P; i ++, color[x = y] = 1) {
        if (fscanf(fout, "%d", &y) != 1 ||
            y < 1 || y > N || color[y] || i > 1 && !edge_exists(x, y)) {
            judge_exit(0, "line 2 error");
        }
    }
    for (int i = 1, x; i <= S; i ++, color[x] = 2) {
        if (fscanf(fout, "%d", &x) != 1 || 
            x < 1 || x > N || color[x]) {
            judge_exit(0, "line 3 error");
        }
    }
    for (int i = 1, x; i <= S; i ++, color[x] = 3) {
        if (fscanf(fout, "%d", &x) != 1 || 
            x < 1 || x > N || color[x]) {
            judge_exit(0, "line 4 error");
        }
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "extra output");
    }
    fclose(fout);
    for (int i = 1; i <= M; i ++) {
        if (color[e[i].x] * color[e[i].y] == 6) {
            judge_exit(0, "wrong answer");
        }
    }
    judge_exit(full_score, "ok");
    return 0;
}