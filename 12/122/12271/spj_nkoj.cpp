#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.15lf\n", sco);
    printf("%s\n", rep);
    exit(0);
}

int N = 9, M, K;
char a[15][15];
int r[15], c[15];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            fscanf(fin, "%s", buf);
            a[x][y] = buf[0];
        }
    }
    if (fscanf(fout, "%d", &M) != 1) {
        quitf(0, "read M failed");
    }
    if (M > 700) {
        quitf(0, "M>700");
    }
    for (int i = 1; i <= M; i ++) {
        int x, y, z, t;
        if (fscanf(fout, "%d%d%d", &x, &y, &z) != 3 ||
            x < 1 || x > 8 || y < 1 || y > 8 || z < 0 || z > 1) {
            quitf(0, "read x,y,z failed");
        }
        if (z == 0) {
            t = a[x][y];
            a[x][y] = a[x + 1][y];
            a[x + 1][y] = a[x + 1][y + 1];
            a[x + 1][y + 1] = a[x][y + 1];
            a[x][y + 1] = t;
        } else {
            t = a[x][y];
            a[x][y] = a[x][y + 1];
            a[x][y + 1] = a[x + 1][y + 1];
            a[x + 1][y + 1] = a[x + 1][y];
            a[x + 1][y] = t;
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            int t = a[x][y] - 'A';
            r[x] |= 1 << t;
            c[y] |= 1 << t;
        }
    }
    for (int i = 1; i <= N; i ++) {
        K += r[i] == 0x1ff;
        K += c[i] == 0x1ff;
    }
    sprintf(buf, "M=%d,K=%d", M, K);
    if (M <= 200 && K == 18) {
        quitf(1, buf);
    } else if (M > 700) {
        quitf(0, buf);
    } else {
        double sco = 0.25 * K * (1 - ceil((M - 200) * 0.2) * 0.01);
        quitf(sco, buf);
    }
    return 0;
}