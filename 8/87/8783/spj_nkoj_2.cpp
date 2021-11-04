#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 40000 + 5;

int Na, Nb, M;
char a[MAX_N], b[MAX_N];
int c[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    fscanf(fin, "%s", a + 1);
    fclose(fin);
    fscanf(fout, "%s", b + 1);
    fclose(fout);

    Na = strlen(a + 1);
    for (int i = 1; i <= Na; i ++) {
        M += a[i] == '1';
    }
    if (M == 0) {
        if (strcmp(b + 1, "No")) {
            judge_exit(0, "expect 'No'");
        }
        judge_exit(1, "ok, 'No'");
    }
    Nb = strlen(b + 1);
    if (Nb < Na || Nb >= Na << 1) {
        judge_exit(0, "wrong length");
    }
    for (int i = 1; i <= Nb; i ++) {
        if (b[i] != '1' && b[i] != '0' && b[i] != '+') {
            judge_exit(0, "wrong format");
        }
    }
    for (int i = 1, j = 1; i <= Na; i ++, j ++) {
        for (; j <= Nb && a[i] != b[j]; j ++);
        if (j > Nb || i == 1 && j != 1 || i == Na && j != Nb) {
            judge_exit(0, "wrong expr");
        }
    }
    for (int l = 1, r; l <= Nb; l = r + 1) {
        for (r = l; b[r] == '0' || b[r] == '1'; r ++);
        for (int i = 1, ov = 0; i <= r - l || ov; i ++) {
            if (i <= r - l) c[i] += b[r - i] - '0';
            c[i] += ov, ov = c[i] >> 1, c[i] &= 1;
        }
    }
    for (int i = 1; i <= Na; i ++) {
        c[i] += c[i - 1];
    }
    if (c[Na] != 1) {
        judge_exit(0, "wrong answer");
    }
    judge_exit(1, "ok");
    return 0;
}