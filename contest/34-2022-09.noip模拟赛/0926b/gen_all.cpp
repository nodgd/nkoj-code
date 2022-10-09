#include <bits/stdc++.h>

using namespace std;

int sid, pid;
char fn[100];
mt19937 Rand(0x0926b);

typedef bitset<1024> Bitset;
const int MAX_N = 500000 + 5;
const string OP = "~&|^$";

int n;


void gen_write(string s) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    fprintf(stderr, "sid=%d, pid=%d, len=%d\n", sid, pid, (int)s.length());
    FILE *f = fopen(fn, "w");
    fprintf(f, "%s\n", s.c_str());
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.ans", sid, pid, sid, pid);
    system(fn);
}
string create_whole(Bitset f) {
    vector<int> X;
    for (int x = 0; x < 1 << n; x ++) {
        if (f[x]) X.push_back(x);
    }
    if (X.empty()) {
        string s, t;
        for (int i = 0; i < n; i ++) {
            t = string(1, (char)('A' + i));
            if (s.empty()) {
                s = t;
            } else {
                if (Rand() & 1) s.swap(t);
                s = "(" + s + "|" + t + ")";
            }
        }
        s = "(" + s + "^" + s + ")";
        return s;
    } else {
        string s;
        for (int x: X) {
            string w;
            for (int i = 0; i < n; i ++) {
                string t = string(1, (char)('A' + i));
                if (~x >> i & 1) {
                    int y = Rand() % 3;
                    t = y == 0 ? "(~" + t + ")" :
                        y == 1 ? "(" + t + "$" + t + ")" :
                        "(" + t + "^(" + t + "^(~" + t + ")))";
                } else {
                    int y = Rand() % 3;
                    t = y == 0 ? t :
                        y == 1 ? "(" + t + "|" + t + ")" :
                        "(~(" + t + "$" + t + "))";
                }
                if (w.empty()) {
                    w = t;
                } else {
                    if (Rand() & 1) w.swap(t);
                    w = "(" + w + "&" + t + ")";
                }
            }
            if (s.empty()) {
                s = w;
            } else {
                if (Rand() & 1) s.swap(w);
                s = "(" + s + "|" + w + ")";
            }
        }
        return s;
    }
}
void gen_all() {
    n = sid;
    int N = 1 << n;
    for (int f = 0; f < 1 << N; f ++) {
        string expr = create_whole(Bitset(f));
        gen_write(expr);
    }
}
void gen_full(int n_, int f_) {
    n = n_;
    Bitset f;
    if (f_) f = ~f;
    string expr = create_whole(f);
    gen_write(expr);
}
void gen_rand_out(int n_) {
    n = n_;
    Bitset f;
    for (int i = 0; i < 1 << n; i ++) {
        if (Rand() & 1) {
            f.set(i);
        }
    }
    string expr = create_whole(f);
    gen_write(expr);
}

struct ExprNode {
    char op;
    int a, b;
} node[MAX_N];
string dfs(int i) {
    if (node[i].op == 0) {
        return string(1, (char)node[i].a);
    } else if (node[i].op == '~') {
        string a = dfs(node[i].a);
        return "(~" + a + ")";
    } else {
        string a = dfs(node[i].a);
        string op = string(1, node[i].op);
        string b = dfs(node[i].b);
        return "(" + a + op + b + ")";
    }
}
void gen_rand_expr(int n_) {
    n = n_;
    int m = 100000;
    vector<int> p;
    for (int i = 1; i <= m; i ++) {
        node[i].a = Rand() % n + 'A';
        node[i].b = 0;
        node[i].op = 0;
        p.push_back(i);
    }
    shuffle(p.begin(), p.end(), Rand);
    int total = m;
    while (p.size() > 1) {
        int i = ++ total;
        node[i].op = OP[Rand() % 5];
        node[i].a = node[i].b = 0;
        if (node[i].op == '~') {
            node[i].a = p.back();
            p.back() = i;
        } else {
            node[i].a = p.back();
            p.pop_back();
            node[i].b = p.back();
            if (Rand() & 1) swap(node[i].a, node[i].b);
            p.back() = i;
            int j = Rand() % (int)p.size();
            swap(p[j], p.back());
        }
    }
    string expr = dfs(total);
    if (expr.length() > 500000) {
        gen_rand_expr(n_);
    } else {
        gen_write(expr);
    }
}

int main() {
    sid = 1, pid = 0;
    gen_all();

    
    sid = 2, pid = 0;
    gen_all();

    
    sid = 3, pid = 0;
    gen_full(3, 0);
    gen_full(3, 1);
    for (int i = 1; i <= 10; i ++) gen_rand_out(3);
    for (int i = 1; i <= 10; i ++) gen_rand_expr(3);

    sid = 4, pid = 0;
    gen_full(4, 0);
    gen_full(4, 1);
    for (int i = 1; i <= 10; i ++) gen_rand_out(4);
    for (int i = 1; i <= 10; i ++) gen_rand_expr(4);


    sid = 5, pid = 0;
    gen_full(5, 0);
    gen_full(5, 1);
    gen_full(6, 0);
    gen_full(6, 1);
    gen_full(7, 0);
    gen_full(7, 1);
    for (int i = 1; i <= 5; i ++) gen_rand_out(5);
    for (int i = 1; i <= 5; i ++) gen_rand_expr(5);
    for (int i = 1; i <= 5; i ++) gen_rand_out(6);
    for (int i = 1; i <= 5; i ++) gen_rand_expr(6);
    for (int i = 1; i <= 10; i ++) gen_rand_out(7);
    for (int i = 1; i <= 10; i ++) gen_rand_expr(7);

    sid = 6, pid = 0;
    gen_full(8, 0);
    gen_full(8, 1);
    gen_full(9, 0);
    gen_full(9, 1);
    gen_full(10, 0);
    gen_full(10, 1);
    for (int i = 1; i <= 5; i ++) gen_rand_out(8);
    for (int i = 1; i <= 5; i ++) gen_rand_expr(8);
    for (int i = 1; i <= 5; i ++) gen_rand_out(9);
    for (int i = 1; i <= 5; i ++) gen_rand_expr(9);
    for (int i = 1; i <= 10; i ++) gen_rand_out(10);
    for (int i = 1; i <= 10; i ++) gen_rand_expr(10);

    return 0;
}