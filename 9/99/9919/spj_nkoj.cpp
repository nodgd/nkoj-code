#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[32 << 20];
void judge_exit(double sco) {
    printf("%.1lf\n", sco);
    exit(0);
}

const int MAX_N = 100000 + 5;

int T, N;
char b[MAX_N];
int a[MAX_N], p[MAX_N];

bool fast_binary_search(int x) {
    int l = 1, r = N;
    while (l < r) {
        int mid = l + r >> 1;
        if (a[mid] == x) return 1;
        if (a[mid] < x) l = mid + 1;
        else r = mid - 1;
        // if (p[x] < l || p[x] > r) return 0;
    }
    return a[l] == x;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0);

    double sco = 1;
    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%s", &N, b + 1);
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &a[i]) != 1) judge_exit(0);
            if (a[i] < 1 || a[i] > N || p[a[i]]) judge_exit(0);
            p[a[i]] = i;
        }
        int sp = 0;
        for (int i = 1; i <= N; i ++) {
            bool res = fast_binary_search(i);
            sp += res != (b[i] == '1');
            p[i] = 0;
        }
        if (sp >= 17 || 1 << sp > N + 1) judge_exit(0);
        if (1 < sp && 1 << sp <= N + 1) sco = sco > 0.5 ? 0.5 : sco;
    }
    if (fscanf(fout, "%s", buf) != -1) judge_exit(0);
    judge_exit(sco);
    return 0;
}