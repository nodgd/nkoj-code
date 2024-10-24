#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[8 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 2000 + 5;
const int dx[9] = {-1, -1, -1, 0, 0, 0, 1, 1, 1};
const int dy[9] = {-1, 0, 1, -1, 0, 1, -1, 0, 1};

int N, M;
char a[4][MAX_N], b[MAX_N];

bool read_output_line(int x) {
    if (fscanf(fout, "%s", buf) != 1) return 0;
    if (strlen(buf) != M) return 0;
    for (int y = 0; y < M; y ++) {
        if (buf[y] < '0' || buf[y] > '1') return 0;
        a[x & 3][y] = buf[y];
    }
    return 1;
}
bool check_one_line(int x) {
    fscanf(fin, "%s", b);
    for (int y = 0; y < M; y ++) {
        int c = 0;
        for (int i = 0; i < 9; i ++) {
            int xx = x + dx[i], yy = y + dy[i];
            if (xx < 0 || xx >= N) continue;
            if (yy < 0 || yy >= M) continue;
            c += a[xx & 3][yy] == '1';
        }
        if (c != b[y] - '0') return 0;
    }
    return 1;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int x = 0; x <= N; x ++) {
        if (x < N && !read_output_line(x)) {
            quitf(0, "invalid output");
        }
        if (x > 0 && !check_one_line(x - 1)) {
            quitf(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}