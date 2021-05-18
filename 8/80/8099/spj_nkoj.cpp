#include <cstdio>
#include <cstdlib>

using namespace std;

FILE *fin, *fout;
char buf[1 << 10];

inline void judge_exit(int sco, const char *rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 200000 + 5;

int N, c[MAX_N << 2];
int vis[MAX_N << 2], cnt[MAX_N];
long long sum;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N << 2; i ++) {
        fscanf(fin, "%d", &c[i]);
    }

    for (int i = 1, x; i <= N * 2; i ++) {
        fscanf(fout, "%d", &x);
        if (vis[x]) {
            sprintf(buf, "%d is detected more many times", x);
            judge_exit(0, buf);
        }
        if (x < 1 || x > N * 4) {
            sprintf(buf, "%d is out of range [%d,%d]\n", x, 1, N * 4);
            judge_exit(0, buf);
        }
        if (++ cnt[c[x]] > 2) {
            sprintf(buf, "color %d more than twice", c[x]);
            judge_exit(0, buf);
        }
        vis[x] = 1, sum += x;
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "extra output");
    }
    long long tmp = (N * 4ll) * (N * 4ll + 1ll) / 4;
    if (sum != tmp) {
        sprintf(buf, "sum=%lld but expect %lld\n", sum, tmp);
        judge_exit(0, buf);
    }
    judge_exit(1, "ok");  
    return 0;
}