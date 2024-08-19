#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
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

const int MAX_N = 100000 + 5;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    int T = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        int N = read_int();
        static int x[MAX_N], y[MAX_N], vis[MAX_N];
        for (int i = 1; i <= N; i ++) {
            x[i] = read_int();
            y[i] = read_int();
            vis[i] = 0;
        }
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes") && strcmp(buf, "No")) {
            quitf(0, "invalid output");
        }
        if (!strcmp(buf, "Yes")) {
            for (int i = 1, j, k; i <= N; i += 2) {
                if (fscanf(fout, "%d%d", &j, &k) != 2 || 
                    j < 1 || j > N || k < 1 || k > N || j == k ||
                    vis[j] || vis[k] || x[j] != x[k] && y[j] != y[k]) {
                    quitf(0, "invalid output, id");
                }
                vis[j] = vis[k] = 1;
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}