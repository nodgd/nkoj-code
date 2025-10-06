#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.2lf\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

int n;
char str[4 << 25 | 63], *o = str;
int p[1 << 25], c[30];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &n);
    fread(str, 1, 4 << n, fout);
    for (int i = 0; i < 1 << n; i ++) {
        for (; '0' <= *o && *o <= '9'; o ++) {
            p[i] = p[i] * 10 + (*o - '0');
        }
        if (p[i] < 1 || p[i] > n) {
            quitf(0, "invalid output, p[i] out of range [1,n]");
        }
        c[p[i]] ++;
        if (*o != ' ' && *o != '\n') {
            quitf(0, "invalid output, neither ' ' nor '\\n'");
        }
        o ++;
    }
    for (; *o == ' ' || *o == '\n'; o ++);
    if (*o) {
        quitf(0, "extra output");
    }

    int x = 0, y = 1e9;
    for (int i = 0; i < 1 << n; i ++) {
        if (!str[x]) {
            quitf(0, "wrong answer, not Gray Code");
        }
        str[x] = 0;
        x ^= 1 << p[i] - 1;
    }
    if (x) {
        quitf(0, "wrong answer, not Gray Code final");
    }

    for (int i = 1; i <= n; i ++) {
        x = x < c[i] ? c[i] : x;
        y = y > c[i] ? c[i] : y;
    }
    if (x - y !=  (n & n - 1 ? 2 : 0)) {
        quitf(0.2, "ok, bad Gray Code");
    } else {
        quitf(1.0, "ok, good Gray Code");
    }
    return 0;
}