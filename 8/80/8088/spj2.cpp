#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

using namespace std;

const int MAX_N = 200000 + 5;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    fprintf(stderr, "spj_clock=%d\n", clock());
    exit(0);
}

int N, K, c[4];
char sa[MAX_N], sb[MAX_N];

namespace SplayTree {
    struct Node {
        int val, rev;
        int siz, son[2], fath;
        inline void do_reverse() {
            rev ^= 1;
            int t = son[0];
            son[0] = son[1];
            son[1] = t;
        }
    } node[MAX_N];
    int root;

    inline int which_son(int i) {
        return node[i].fath && i == node[node[i].fath].son[1];
    }
    inline void update(int i) {
        Node &p = node[i];
        p.siz = node[p.son[0]].siz + node[p.son[1]].siz + 1;
    }
    inline void pushdown(int i) {
        if (!i) return;
        Node &p = node[i];
        if (!p.rev) return;
        p.rev = 0;
        if (p.son[0]) {
            node[p.son[0]].do_reverse();
        }
        if (p.son[1]) {
            node[p.son[1]].do_reverse();
        }
    }
    void rotate(int i) {
        int c = which_son(i);
        int j = node[i].fath, k = node[j].fath;
        (j == root ? root : node[k].son[which_son(j)]) = i;
        node[i].fath = k;
        node[j].fath = i;
        node[node[i].son[c ^ 1]].fath = j;
        node[j].son[c] = node[i].son[c ^ 1];
        node[i].son[c ^ 1] = j;
        update(j), update(i);
    }
    void splay(int i) {
        for (int j; i != root; rotate(i)) {
            j = node[i].fath;
            pushdown(node[j].fath), pushdown(j), pushdown(i);
            if (node[j].fath) {
                rotate(which_son(i) == which_son(j) ? j : i);
            }
        }
        pushdown(i);
    }
    void init(const char s[]) {
        for (int i = 1; i <= N; i ++) {
            node[i].val = s[i];
            node[i].son[0] = i - 1;
            node[i].fath = i + 1;
            update(i);
        }
        node[root = N].fath = 0;
    }
    void do_reverse(int p) {
        if (p == N) {
            node[root].do_reverse();
        } else {
            p ++;
            int i;
            for (i = root; i;) {
                pushdown(i);
                int lsiz = node[node[i].son[0]].siz;
                if (p <= lsiz) {
                    i = node[i].son[0];
                } else if (p == lsiz + 1) {
                    break;
                } else {
                    p -= lsiz + 1;
                    i = node[i].son[1];
                }
            }
            assert(i);
            splay(i);
            node[node[i].son[0]].do_reverse();
        }
    }
    void sprint_dfs(int i, char* &s) {
        if (!i) return;
        pushdown(i);
        sprint_dfs(node[i].son[0], s);
        *++ s = node[i].val;
        sprint_dfs(node[i].son[1], s);
    }
    void sprint(char *s) {
        sprint_dfs(root, s);
    }
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%s%s", sa + 1, sb + 1);
    N = strlen(sa + 1);
    for (int i = 2; i <= N; i += 2) {
        c[sa[i - 1] - '0' << 1 | sa[i] - '0'] ++;
        c[sb[i - 1] - '0' << 1 | sb[i] - '0'] --;
    }

    if (fscanf(fout, "%d", &K) != 1) {
        judge_exit(0, "K not found");
    }
    if (c[0] || c[3]) {
        if (K != -1) {
            sprintf(buf, "K: expect -1 buf find %d", K);
            judge_exit(0, buf);
        }
    } else {
        if (K < 0 || K > N + 1) {
            sprintf(buf, "K: expect [0,%d] buf find %d", N + 1, K);
            judge_exit(0, buf);
        }
        SplayTree::init(sa);
        for (int i = 1, p; i <= K; i ++) {
            if (fscanf(fout, "%d", &p) != 1) {
                sprintf(buf, "K=%d but p[%d] not found", K, i);
                judge_exit(0, buf);
            }
            if (p < 1 || p > N || (p & 1)) {
                sprintf(buf, "p[%d]=%d unaccepted", i, p);
                judge_exit(0, buf);
            }
            SplayTree::do_reverse(p);
        }
        SplayTree::sprint(sa);
        for (int i = 1; i <= N; i ++) {
            if (sa[i] != sb[i]) {
                sprintf(buf, "final a[%d]=%c but b[%d]=%c", i, sa[i], i, sb[i]);
                judge_exit(0, buf);
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(full_score, "ok");
    return 0;
}