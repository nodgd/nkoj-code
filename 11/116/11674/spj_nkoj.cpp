#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1000 + 5;

int N, T, K;
vector<int> a[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &T);
    if (fscanf(fout, "%d", &K) != 1 || K < 0 || K > T) {
        quitf(0, "invalid output, read K failed");
    }
    for (int i = 1; i <= N; i ++) {
        a[i].resize(3);
        for (int j = 0; j < 3; j ++) {
            fscanf(fin, "%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= K; i ++) {
        int x = 0, y = 0;
        if (fscanf(fout, "%d%d", &x, &y) != 2 ||
            x < 1 || x > N + 1 || y < 1 || y > N + 1 || x == y) {
            quitf(0, "invalid output, read x,y failed");
        }
        if (a[x].size() <= 0) {
            quitf(0, "wrong answer, a[x].size() <= 0");
        }
        if (a[y].size() >= 3) {
            quitf(0, "wrong answer, a[y].size() >= 3");
        }
        a[y].push_back(a[x].back());
        a[x].pop_back();
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    for (int i = 1; i <= N + 1; i ++) {
        if (a[i].size() == 3) {
            if (a[i][0] != a[i][1] || a[i][0] != a[i][2]) {
                quitf(0, "wrong answer, a[i][0] != a[i][1] || a[i][0] != a[i][2]");
            }
        } else if (a[i].size() != 0) {
            quitf(0, "wrong answer, a[i].size() != 0 && a[i].size() != 3");
        }
    }
    quitf(1, "ok");
    return 0;
}