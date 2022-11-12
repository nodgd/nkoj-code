#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 2000000 + 5;

int N;
long long Ans, ans;
char s[MAX_N];

namespace SAM {
    struct Node {
        int go[2], fail, len;
    } node[MAX_N];
    int root, total, last;

    void init() {
        root = total = last = 1;
    }
    void insert(int c) {
        int p = last, np = ++ total;
        last = np;
        node[np].len = node[p].len + 1;
        for (; p && !node[p].go[c]; p = node[p].fail) {
            node[p].go[c] = np;
        }
        if (!p) {
            node[np].fail = root;
            ans += node[np].len;
        } else {
            int q = node[p].go[c];
            if (node[q].len == node[p].len + 1) {
                node[np].fail = q;
                ans += node[np].len - node[q].len;
            } else {
                int nq = ++ total;
                node[nq].len = node[p].len + 1;
                node[nq].fail = node[q].fail;
                for (int i = 0; i < 2; i ++) {
                    node[nq].go[i] = node[q].go[i];
                }
                node[q].fail = nq;
                node[np].fail = nq;
                ans += node[np].len - node[nq].len;
                for (; ; p = node[p].fail) {
                    if (node[p].go[c] == q) {
                        node[p].go[c] = nq;
                    }
                    if (p == root) break;
                }
            }
        }
    }
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &N);
    if (1) {
        int k;
        for (k = 1; (1 << k) + k - 1 <= N; k ++);
        Ans = (1 << k) - 2;
        Ans += (N - k + 2ll) * (N - k + 1) / 2;
    }
    if (fscanf(fout, "%s", s + 1) != 1 || strlen(s + 1) != N) {
        judge_exit(0, "read string failed");
    }
    SAM::init();
    for (int i = 1; i <= N; i ++) {
        SAM::insert(s[i] - '0');
    }
    // printf("Ans=%lld, ans=%lld\n", Ans, ans);

    sprintf(s, "std_ans=%lld, user_ans=%lld", Ans, ans);
    if (ans < min(Ans - 100, Ans / 2)) {
        judge_exit(0, s);
    } else if (ans < Ans - 100) {
        judge_exit(full_score * 0.2, s);
    } else if (ans < Ans - 40) {
        judge_exit(full_score * 0.3, s);
    } else if (ans < Ans - 10) {
        judge_exit(full_score * 0.5, s);
    } else if (ans < Ans - 4) {
        judge_exit(full_score * 0.7, s);
    } else if (ans < Ans) {
        judge_exit(full_score * 0.8, s);
    } else {
        judge_exit(full_score, s);
    }
    return 0;
}