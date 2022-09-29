#include <bits/stdc++.h>

using namespace std;

char buf[128 << 20];
FILE *fin, *fout, *fsco, *frep;
int full_score;

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

typedef bitset<1024> Bitset;
const int MAX_N = 500000 + 5;

int bp[MAX_N], vis[150];
int n, root, total;
struct ExprNode {
    char op;
    int a, b;
} node[MAX_N];
string var;
Bitset val[15], expr_ans, expr_out;

void build_tree(int &i, int l, int r) {
    node[i = ++ total] = node[MAX_N - 1];
    if (l > r) {
        judge_exit(0, "invalid expr");
    } else if (l == r) {
        node[i].a = buf[l];
    } else {
        if (buf[l] != '(' || buf[r] != ')' || bp[l] != r) {
            judge_exit(0, "invalid side");
        }
        if (buf[l + 1] == '~') {
            node[i].op = '~';
            build_tree(node[i].a, l + 2, r - 1);
        } else {
            int m = buf[l + 1] == '(' ? bp[l + 1] + 1 : l + 2;
            node[i].op = buf[m];
            build_tree(node[i].a, l + 1, m - 1);
            build_tree(node[i].b, m + 1, r - 1);
        }
    }
}
Bitset calcul_expr(int i) {
    if (!node[i].op) {
        int j = vis[node[i].a] - 1;
        return val[j];
    } else if (node[i].op == '~') {
        Bitset t = calcul_expr(node[i].a);
        return ~t;
    } else {
        Bitset t1 = calcul_expr(node[i].a);
        Bitset t2 = calcul_expr(node[i].b);
        switch (node[i].op) {
            case '&': return t1 & t2;
            case '|': return t1 | t2;
            case '^': return t1 ^ t2;
            case '$': return ~(t1 & t2);
        }
    }
    return Bitset(0);
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    if (1) {
        fscanf(fin, "%s", buf);
        int len = strlen(buf);
        stack<int> s;
        for (int i = 0; i < len; i ++) {
            if (buf[i] == '(') {
                s.push(i);
            } else if (buf[i] == ')') {
                bp[s.top()] = i;
                s.pop();
            }
            if ('A' <= buf[i] && buf[i] <= 'Z' && !vis[buf[i]]) {
                var += buf[i];
                vis[buf[i]] = 1;
            }
        }
        sort(var.begin(), var.end());
        n = var.size();
        for (int i = 0; i < n; i ++) {
            vis[var[i]] = i + 1;
        }
        build_tree(root, 0, len - 1);
        for (int x = 0; x < 1 << n; x ++) {
            for (int i = 0; i < n; i ++) {
                if (x >> i & 1) {
                    val[i].set(x);
                }
            }
        }
        expr_ans = calcul_expr(root);
        for (int i = 0; i < 1 << n; i ++) {
            printf("%d", (int)expr_ans[i]);
        }
        printf("\n");
        total = root = 0;
    }
    if (1) {
        if (fscanf(fout, "%s", buf) != 1) {
            judge_exit(0, "invalid");
        }
        int len = strlen(buf);
        if (len < 1 || len > 5000000) {
            judge_exit(0, "invalid length");
        }
        stack<int> s;
        vis['('] = 1;
        vis[')'] = 1;
        vis['$'] = 1;
        for (int i = 0; i < len; i ++) {
            if (!vis[buf[i]]) {
                judge_exit(0, "invalid char");
            }
            bp[i] = 0;
            if (buf[i] == '(') {
                s.push(i);
            } else if (buf[i] == ')') {
                if (s.empty()) {
                    judge_exit(0, "invalid brackets");
                }
                bp[s.top()] = i;
                s.pop();
            }
        }
        if (s.size()) {
            judge_exit(0, "invalid brackets");
        }
        build_tree(root, 0, len - 1);
        expr_out = calcul_expr(root);
        for (int i = 0; i < 1 << n; i ++) {
            printf("%d", (int)expr_out[i]);
        }
        printf("\n");
        if (expr_ans != expr_out) {
            judge_exit(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(full_score, "ok");
    return 0;
}