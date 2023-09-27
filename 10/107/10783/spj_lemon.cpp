#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];
void quitf(int sco, const char *rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 1000000 +  5;

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    int N, Kans, K;
    static bool vis[MAX_N];
    fscanf(fin, "%d", &N);
    fclose(fin);

    fscanf(fans, "%d", &Kans);
    fclose(fans);

    if (fscanf(fout, "%d", &K) != 1 || K != Kans) {
        quitf(0, "wrong answer, line 1");
    }
    for (int i = 1, x, y = 0; i <= K; i ++) {
        if (fscanf(fout, "%d", &x) != 1 || vis[x] || y && __gcd(x, y) == 1) {
            quitf(0, "wrong answer, line 2");
        }
        vis[y = x] = 1;
    }
    fclose(fout);

    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(full_score, "ok");
    return 0;
}