#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const int M_Limit = 345678;

int N, M;
int a[MAX_N], b[MAX_N];

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

struct Pair {
    int x, y;
} s[MAX_SEG], qres;
Pair operator + (const Pair &u, const Pair &v) {
    return (Pair){a[u.x] < a[v.x] ? u.x : v.x, a[u.y] > a[v.y] ? u.y : v.y};
}
void segment_build(int i, int l, int r) {
    if (l == r) { s[i] = (Pair) {l, l}; return; }
    int mid = l + r >> 1;
    segment_build(i << 1, l, mid);
    segment_build(i << 1 | 1, mid + 1, r);
    s[i] = s[i << 1] + s[i << 1 | 1];
}
void segment_modify(int i, int l, int r, int mp) {
    if (l == r) return;
    mp <= l + r >> 1 ? 
    segment_modify(i << 1, l, l + r >> 1, mp) :
    segment_modify(i << 1 | 1, l + r + 2 >> 1, r, mp);
    s[i] = s[i << 1] + s[i << 1 | 1];
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) { qres = qres + s[i]; return; }
    int mid = l + r >> 1;
    if (ql <= mid) segment_query(i << 1, l, mid, ql, qr);
    if (mid < qr) segment_query(i << 1 | 1, mid + 1, r, ql, qr);
}

int main() {
    fin = fopen("input.txt", "r");
    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) fscanf(fin, "%d", &a[i]);
    for (int i = 1; i <= N; i ++) fscanf(fin, "%d", &b[i]);
    fclose(fin);
    
    fout = fopen("output.txt", "r");
    if (fscanf(fout, "%d", &M) != 1 || M < 0 || M > M_Limit) {
        judge_exit(0);
    }
    segment_build(1, 1, N);
    a[0] = 0, a[N + 1] = N + 1;
    for (int i = 1; i <= M; i ++) {
        int l, r;
        if (fscanf(fout, "%d%d", &l, &r) != 2 || 
            l < 1 || l > N || r < 1 || r > N || l >= r) {
            judge_exit(0);
        }
        qres.x = N + 1, qres.y = 0;
        segment_query(1, 1, N, l, r);
        swap(a[qres.x], a[qres.y]);
        segment_modify(1, 1, N, qres.x);
        segment_modify(1, 1, N, qres.y);
    }
    if (fscanf(fout, "%s", buf) != -1) judge_exit(0);
    fclose(fout);

    for (int i = 1; i <= N; i ++) {
        if (a[i] != b[i]) judge_exit(0);
    }
    judge_exit(1);
    return 0;
}