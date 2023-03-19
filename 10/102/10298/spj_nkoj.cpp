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

int T, N, P;

int power_mod(int a, int b, int p) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) {
            c = 1ll * c * a % p;
        }
        a = 1ll * a * a % p;
    }
    return c;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &P);
        int x, y, z, xx, yy, zz;
        if (fscanf(fout, "%d%d%d", &x, &y, &z) != 3) {
            quitf(0, "read x,y,z failed");
        }
        if (!(1 <= x && x < y && y < z && z <= P - 1)) {
            quitf(0, "x,y,z out of range");
        }
        int a = (0ll + x + y + z) % P;
        x = power_mod(x, N, P);
        y = power_mod(y, N, P);
        z = power_mod(z, N, P);
        int b = (0ll + x + y + z) % P;
        xx = 1ll * x * x % P;
        yy = 1ll * y * y % P;
        zz = 1ll * z * z % P;
        int c = (0ll + xx + yy + zz) % P;
        xx = 1ll * xx * x % P;
        yy = 1ll * yy * y % P;
        zz = 1ll * zz * z % P;
        int d = (0ll + xx + yy + zz) % P;
        int dd = 1ll * a * b % P * c % P;
        if (d != dd) {
            quitf(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}