#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 5000 + 5;

struct BigInt {
    int n, x[MAX_N];
    void read(FILE *&f, char name);
    void addeq(const BigInt &t);
    bool find(const BigInt &t) const;
} X, Y, S;

void BigInt::read(FILE *&f, char name) {
    if (fscanf(f, "%s", buf) != 1) {
        quitf(0, "BigInt: read failed, scanf");
    }
    n = strlen(buf);
    for (int i = 0; i < n; i ++) {
        if (buf[i] < '0' || buf[i] > '9') {
            quitf(0, "BigInt: read failed, [0-9]");
        }
        x[n - i] = buf[i] - '0';
    }
    if (name == 'X') {
        if (buf[0] == '0') {
            quitf(0, "BigInt: read failed, X has leading zero");
        }
        if (n <= 50 || n > 5000) {
            quitf(0, "BigInt: read failed, X length not in [51, 5000]");
        }
    }
}
void BigInt::addeq(const BigInt &t) {
    for (int i = 1, ov = 0; i <= n || i <= t.n || ov; i ++) {
        x[i] += t.x[i] + ov;
        ov = x[i] >= 10;
        x[i] -= ov * 10;
        n = n < i ? i : n;
    }
}
bool BigInt::find(const BigInt &t) const {
    static int f[MAX_N];
    f[1] = 0;
    for (int i = 2, j = 0; i <= t.n; i ++) {
        for (; j && t.x[i] != t.x[j + 1]; j = f[j]);
        f[i] = j += t.x[i] == t.x[j + 1];
    }
    for (int i = 1, j = 0; i <= n; i ++) {
        for (; j && x[i] != t.x[j + 1]; j = f[j]);
        j += x[i] == t.x[j + 1];
        if (j == t.n) return 1;
    }
    return 0;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    X.read(fout, 'X');
    S.read(fout, 'S');
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    for (int i = 1; i <= 1000; i ++) {
        Y.addeq(X);
        if (!S.find(Y)) {
            sprintf(buf, "wrong answer, X*%d is not substring of S", i);
            quitf(0, buf);
        }
    }
    quitf(1, "ok");
    return 0;
}