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

const int MAX_N = 100 + 5;
const int MAX_L = 100000 + 5;

int N, L, L0, L1, a[MAX_N];
char s1[MAX_L], s2[MAX_L];
int fath[MAX_L], nb, b[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }

    if (fscanf(fout, "%d", &L) != 1 || L < N || L > 1e5) {
        quitf(0, "invalid output, L");
    }
    if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != L) {
        quitf(0, "invalid output, s1");
    }
    strcpy(s1 + 1, buf);
    if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != L) {
        quitf(0, "invalid output, s2");
    }
    strcpy(s2 + 1, buf);
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    for (int i = 1; i <= L; i ++) {
        L0 += s1[i] == '0';
        L1 += s2[i] == '1';
    }
    if (L0 + L1 != L) {
        quitf(0, "invalid output, cnt[0] != cnt[0]");
    }

    for (int i = 1; i <= L; i ++) {
        fath[i] = i;
    }
    for (int i = 1, j = 1; ; i ++, j ++) {
        for (; s1[i] == '1'; i ++);
        for (; s2[j] == '1'; j ++);
        if (i > L || j > L) break;
        fath[get_fath(i)] = get_fath(j);
    }
    for (int i = 1, j = 1; ; i ++, j ++) {
        for (; s1[i] == '0'; i ++);
        for (; s2[j] == '0'; j ++);
        if (i > L || j > L) break;
        fath[get_fath(i)] = get_fath(j);
    }

    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (get_fath(i) == get_fath(j)) {
                if (a[i] != a[j]) {
                    quitf(0, "wrong answer, a[i] != a[j]");
                }
            } else {
                if (a[i] == a[j]) {
                    quitf(0, "wrong answer, a[i] == a[j]");
                }
            }
        }
    }
    quitf(1, "ok");
    return 0;
}