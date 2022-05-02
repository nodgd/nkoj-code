#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

/////////////// 套个标算，by nodgd

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;
int T, N;
char s[MAX_N];
int pa[MAX_N], pb[MAX_N], w[MAX_N], p[MAX_N];
struct Node {
    int min, lazy;
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_update(int i) {
    node[i].min = min(node[i << 1].min, node[i << 1 | 1].min);
}
void segment_pushdown(int i) {
    int lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].min += lz;
    node[i << 1].lazy += lz;
    node[i << 1 | 1].min += lz;
    node[i << 1 | 1].lazy += lz;
}
void segment_build(int i, int l, int r) {
    node[i].lazy = 0;
    if (l == r) {
        w[l] += w[l - 1];
        node[i].min = w[l];
    } else {
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].min += mv;
        node[i].lazy += mv;
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid < mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}
int segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].min;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int res = 1e9;
    if (ql <= mid) {
        res = min(res, segment_query(i << 1, l, mid, ql, qr));
    }
    if (mid < qr) {
        res = min(res, segment_query(i << 1 | 1, mid + 1, r, ql, qr));
    }
    return res;
}
void segment_print(int i, int l, int r) {
    if (l == r) {
        printf("%d,", node[i].min);
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    segment_print(i << 1, l, mid);
    segment_print(i << 1 | 1, mid + 1, r);
}
#undef mid

int solve() {
    if (N & 1) {
        return -1;
    }
    for (int i = 1; i <= N; i ++) {
        int a = pa[i], b = pb[i], c;
        c = s[a] == '(' ? a : b;
        w[c] = s[c] == '(' ? 1 : -1;
        w[a + b - c] = 0;
        p[a] = b, p[b] = a;
    }
    segment_build(1, 1, N << 1);
    if (node[1].min < 0) {
        return -1;
    }

    int K = w[N << 1];
    for (int i = N << 1; i >= 1; i --) {
        w[i] -= w[i - 1];
    }
    for (int i = N << 1; i >= 1 && K; i --) {
        int j = p[i], x = min(i, j), y = max(i, j), t1, t2;
        if (s[i] != s[j] && w[i] + w[j] == 1) {
            t1 = segment_query(1, 1, N << 1, x, y - 1);
            t2 = segment_query(1, 1, N << 1, y, N << 1);
            if (t1 >= 1 && t2 >= 2) {
                segment_modify(1, 1, N << 1, i, N << 1, -1);
                segment_modify(1, 1, N << 1, j, N << 1, -1);
                K -= 2, w[i] --, w[j] --;
            }
        }
    }
    if (K) {
        return -1;
    }
    // 打印方案
    // for (int i = 1; i <= N; i ++) {
    //     int t = w[pa[i]] ? 0 : 1;
    //     printf("%d%c", t, i < N ? ' ' : '\n');
    // }
    return 0;
}

///////////////// 标算结束

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }
    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        fscanf(fin, "%s", s + 1);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d%d", &pa[i], &pb[i]);
        }
        int ans = solve(), res;

        if (ans == -1) {
            if (fscanf(fout, "%d", &res) != 1) {
                sprintf(buf, "invalid output on test %d", tid);
                judge_exit(0, buf);
            } else if (res != -1) {
                sprintf(buf, "wrong answer on test %d, expect -1", tid);
                judge_exit(0, buf);
            }
        } else {
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%d", &res) != 1) {
                    sprintf(buf, "invalid output on test %d", tid);
                    judge_exit(0, buf);
                } else if (res != 0 && res != 1) {
                    sprintf(buf, "invalid output on test %d, expect 0/1", tid);
                    judge_exit(0, buf);
                }
                s[res ? pa[i] : pb[i]] = '.';
            }
            int cnt = 0;
            for (int i = 1; i <= N << 1; i ++) {
                if (s[i] == '(') cnt ++;
                if (s[i] == ')' && -- cnt < 0) break;
            }
            if (cnt) {
                sprintf(buf, "wrong answer on test %d, illegal scheme", tid);
                judge_exit(0, buf);
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    sprintf(buf, "all %d test(s) are OK", T);
    judge_exit(1, buf);
    return 0;
}
