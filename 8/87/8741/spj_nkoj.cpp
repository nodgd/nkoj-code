#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <unordered_map>

using namespace std;

FILE *fin, *fout;
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}
int read_int(FILE *&f, int l = INT_MIN, int r = INT_MAX) {
    int x = 0;
    if (fscanf(f, "%d", &x) != 1) judge_exit(0);
    if (x < l || x > r) judge_exit(0);
    return x;
}

typedef long long i64;
const int MAX_N = 15000 + 5;

int N, a[MAX_N], M, K;
unordered_map<i64, int> f;

int main() {
    fin = fopen("input.txt", "r");
    fscanf(fin, "%d", &N);
    fclose(fin);

    fout = fopen("output.txt", "r");
    M = read_int(fout, 0, 5e5);
    for (int i = 1; i <= N; i ++) a[i] = i;
    K = N;
    for (int i = 1; i <= M; i ++) {
        int x = read_int(fout, 1, N);
        int y = read_int(fout, 1, N);
        i64 xy = (i64)a[x] << 32 | a[y];
        if (!f.count(xy)) f[xy] = ++ K;
        a[x] = a[y] = f[xy];
    }
    sort(a + 1, a + 1 + N);
    K = unique(a + 1, a + 1 + N) - a - 1;
    judge_exit(K <= 2);
    return 0;
}