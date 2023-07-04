#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

int N;
long long Ans, ans;
map<int,int> cnt;

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        int a, b;
        fscanf(fin, "%d%d", &a, &b);
        cnt[a] = b;
    }
    fclose(fin);

    fscanf(fans, "%lld", &Ans);
    fclose(fans);

    if (fscanf(fout, "%lld", &ans) != 1 || ans != Ans) {
        quitf(0, "wrong answer, Ans != ans");
    }
    ans = 0;
    for (int i = 1; i <= 1e6; i ++) {
        int c = 0, x = 0, y = 0, t = 0;
        t = fscanf(fout, "%d%d%d", &c, &x, &y);
        if (t == -1) break;
        if (t != 3) {
            quitf(0, "invalid output");
        }
        if (!cnt.count(x) || cnt[x] < c * 2) {
            quitf(0, "wrong answer, cnt[x] not enough");
        }
        cnt[x] -= c * 2;
        if (!cnt.count(y) || cnt[y] < c) {
            quitf(0, "wrong answer, cnt[y] not enough");
        }
        cnt[y] -= c;
        ans += c;
    }
    if (ans != Ans) {
        quitf(0, "wrong anwer, method != ans");
    }
    quitf(full_score, "ok");
    return 0;
}