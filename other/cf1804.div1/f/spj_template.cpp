const int Ans[] = {0, };

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int N, M, Q;
int ans[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d%d", &N, &M, &Q);
    for (int i = 0; i <= Q; i ++) {
        if (fscanf(fout, "%d", &ans[i]) != 1) {
            quitf(0, "read ans[i] failed");
        }
        int l = Ans[i] + 1 >> 1;
        int r = Ans[i] << 1;
        if (ans[i] < l || ans[i] > r) {
            quitf(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}