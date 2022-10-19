#include <bits/stdc++.h>

using namespace std;

typedef bitset<1024> Bitset;
const int MAX_N = 500000 + 5;

char buf[MAX_N];
int bp[MAX_N], vis[100];
string var;
int n, root, total;
struct ExprNode {
    char op;
    int a, b;
} node[MAX_N];
Bitset val[15], expr_out;

void build_tree(int &i, int l, int r) {
    i = ++ total;
    if (l == r) {
        node[i].a = buf[l];
    } else if (buf[l + 1] == '~') {
        node[i].op = '~';
        build_tree(node[i].a, l + 2, r - 1);
    } else {
        int m = buf[l + 1] == '(' ? bp[l + 1] + 1 : l + 2;
        node[i].op = buf[m];
        build_tree(node[i].a, l + 1, m - 1);
        build_tree(node[i].b, m + 1, r - 1);
    }
}
Bitset calcul_expr(int i) {
    if (!node[i].op) {
        int j = vis[node[i].a] - 1;
        return val[j];
    } else if (node[i].op == '~') {
        Bitset t =calcul_expr(node[i].a);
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

string gen_true() {
    static char ss[100];
    static string s;
    if (!ss[0]) {
        sprintf(ss, "((%c$%c)$%c)", var[0], var[0], var[0]);
        s = ss;
    }
    return s;
}
string gen_var(int i, int x) {
    if (x) return var.substr(i, 1);
    return string("(") + var[i] + "$" + var[i] + ")";
}
string gen_multi_and(int x) {
    string res = gen_var(0, x & 1), res_h;
    for (int i = 1; i < n; i ++) {
        string tmp = gen_var(i, x >> i & 1);
        res_h += "((";
        res += string("$") + tmp + ")$" + gen_true() + ")";
    }
    return res_h + res;
}
string gen_none() {
    static char ss[1000] = "(((c$c)$c)$((c$c)$c))";
    string s = ss;
    for (int i = 0; i < (int)s.length(); i ++) {
        if (s[i] == 'c') s[i] = var[0];
    }
    return s;
}
string gen_whole() {
    string res, res_h;
    for (int x = 0; x < 1 << n; x ++) {
        if (!expr_out[x]) continue;
        if (res.length() == 0) {
            res = gen_multi_and(x);
        } else {
            string tmp = gen_multi_and(x);
            res_h += "((";
            res += string("$") + gen_true() + ")$(" + tmp + "$" + gen_true() + "))";
        }
    }
    res = res_h + res;
    if (res.empty()) {
        res = gen_none();
    }
    return res;
}

int main() {
    scanf("%s", buf);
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
    n = var.size();
    sort(var.begin(), var.end());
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
    expr_out = calcul_expr(root);
    string ans = gen_whole();
    printf("%s\n", ans.c_str());
    // fprintf(stderr, "clock=%d\n", clock());
    return 0;
}