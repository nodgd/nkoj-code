#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 500000 + 5;
const int MAX_H = 1e9;

int N, a[MAX_N], b[MAX_N], h[MAX_N], s[MAX_N], st;

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &h[i]) != 1 || 
            h[i] < 1 || h[i] > MAX_H) {
            quitf(0, "invalid output, h[i]");
        }
        fscanf(fin, "%d", &a[i]);
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    
    h[0] = h[N + 1] = MAX_H + 1;
    s[st = 0] = 0;
    for (int i = 1, la; i <= N; i ++) {
        for (la = 0; h[s[st]] <= h[i]; st --) la = s[st];
        b[i] += h[la] == h[i] ? st + i - la : st + i - s[st] - 1;
        s[++ st] = i;
    }
    s[st = 0] = N + 1;
    for (int i = N, la; i >= 1; i --) {
        for (la = 0; h[s[st]] <= h[i]; st --) la = s[st];
        b[i] += h[la] == h[i] ? st + la - i : st + s[st] - i - 1;
        s[++ st] = i;
    }

    for (int i = 1; i <= N; i ++) {
        if (a[i] != b[i]) {
            quitf(0, "wrong answer, bad array");
        }
    }
    quitf(full_score, "ok");
    return 0;
}