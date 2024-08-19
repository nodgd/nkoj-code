#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.2lf\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;
int N, a[MAX_N], b[MAX_N];
vector<int> e[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    int cnt[4] = {};
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
        cnt[a[i]] ++;
        if (i > 0 && a[i] == a[i - 1]) cnt[3] ++;
    }
    if (a[1] == a[N]) cnt[3] ++;
    int Ans = cnt[0] && cnt[1] && cnt[2] && !cnt[3];

    if (!Ans) {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "no")) {
            quitf(0, "wrong answer, line 1");
        }
    } else {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "yes")) {
            quitf(0, "wrong answer, line 1");
        }
        for (int i = 1; i <= N - 3; i ++) {
            int x, y;
            if (fscanf(fout, "%d%d", &x, &y) != 2) {
                quitf(0.1, "invalid output, read failed");
            }
            if (x > y) swap(x, y);
            if (y - x <= 1 || x == 1 && y == N) {
                quitf(0.1, "invalid output, bad diagonal");
            }
            e[y].push_back(x);
        }
        e[N].push_back(1);
        
        static int s[MAX_N], top;
        for (int i = 1; i <= N; i ++) {
            sort(e[i].begin(), e[i].end());
            reverse(e[i].begin(), e[i].end());
            for (int j: e[i]) {
                if (top < 2) {
                    quitf(0.1, "top < 2");
                }
                int x = s[top --];
                if (s[top] != j) {
                    quitf(0.1, "s[top] != j");
                }
                if (a[x] == a[i] || a[x] == a[j] || a[i] == a[j]) {
                    quitf(0, "a[x] == a[i] || a[x] == a[j] || a[i] == a[j]");
                }
            }
            s[++ top] = i;
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0.1, "extra output");
    }
    quitf(1, "ok");
    return 0;
}