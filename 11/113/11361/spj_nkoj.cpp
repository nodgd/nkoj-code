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

typedef long long i64;
const int MAX_N = 100000 + 5;
const i64 BASE = 1e13;

int N;
bool isp[MAX_N];
int pn, pr[MAX_N / 10];
int fath[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

struct BigInt {
    int l;
    i64 v[MAX_N / 13 + 5];
    void read(FILE* &f) {
        if (fscanf(f, "%s", buf) != 1) {
            quitf(0, "BigInt: read failed");
        }
        int len = strlen(buf);
        if (len < 1 || len > 1e5) {
            quitf(0, "BigInt: length error");
        }
        if (buf[0] == '0') {
            quitf(0, "BigInt: prefix '0'");
        }
        l = (len - 1) / 13;
        for (int i = 0; i < len; i ++) {
            if (buf[i] < '0' || buf[i] > '9') {
                quitf(0, "BigInt: char out of range '0'~'9'");
            }
            int j = (len - 1 - i) / 13;
            v[j] = v[j] * 10 + (buf[i] - '0');
        }
    }
    int mod(int p) {
        int res = 0;
        for (int i = l; i >= 0; i --) {
            res = (res * BASE + v[i]) % p;
        }
        return res;
    }
} L;

void init_prime() {
    for (int i = 2; i <= N; i ++) {
        isp[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (isp[i]) {
            pr[++ pn] = i;
        }
        for (int j = 1, k; j <= pn && i * pr[j] <= N; j ++) {
            isp[i * pr[j]] = 0;
            if (i % pr[j] == 0) break;
        }
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    if (N <= 16) {
        if (fscanf(fout, "%[^\n]\n", buf) != 1) {
            quitf(0, "read line failed");
        }
        if (strcmp(buf, "No solution")) {
            quitf(0, "expect 'No solution'");
        }
        if (fscanf(fout, "%s", buf) != -1) {
            quitf(0, "extra output");
        }
        quitf(1, "ok, 'No solution'");
    }
    L.read(fout);
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    init_prime();
    for (int i = 0; i < N; i ++) fath[i] = i;
    for (int i = 1; i <= pn; i ++) {
        int p = pr[i], x = (p - L.mod(p)) % p;
        for (int y = x + p; y < N; y += p) {
            fath[get_fath(y)] = get_fath(x);
        }
    }
    for (int i = 0; i < N; i ++) {
        if (get_fath(i) != get_fath(0)) {
            quitf(0, "not connected");
        }
    }
    quitf(1, "ok");
    return 0;
}