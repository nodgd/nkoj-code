#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;

int T, R, B, ans;
struct Point {
    int c, x, y;
    bool operator < (const Point &t) const {
        return x < t.x || x == t.x && y < t.y;
    }
} p[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &R, &B);
        if ((R & 1) || !R && (B & 1)) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "No")) {
                quitf(0, "wrong answer, expect No");
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
                quitf(0, "wrong answer, expect Yes");
            }
            for (int i = 0; i < R + B; i ++) {
                fscanf(fout, "%s%d%d", buf, &p[i].x, &p[i].y);
                if (p[i].x < 1 || p[i].y > 1e9 || p[i].y < 1 || p[i].y > 1e9) {
                    quitf(0, "wrong answer, axis out of range");
                }
                if (strlen(buf) != 1 || (buf[0] != 'R' && buf[0] != 'B')) {
                    quitf(0, "wrong answer, color out of range");
                }
                p[i].c = buf[0] == 'R' ? 1 : 2;
            }
            p[R + B] = p[0];
            for (int i = 0; i < R + B; i ++) {
                int dx = p[i].x - p[i + 1].x;
                int dy = p[i].y - p[i + 1].y;
                dx = dx >= 0 ? dx : -dx;
                dy = dy >= 0 ? dy : -dy;
                if (dx > 1 || dy > 1 || dx + dy != p[i].c) {
                    quitf(0, "wrong answer, cannot one move");
                }
            }
            sort(p, p + R + B);
            for (int i = 1; i < R + B; i ++) {
                if (p[i].x == p[i - 1].x && p[i].y == p[i - 1].y) {
                    quitf(0, "wrong answer, not unique");
                }
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}