#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int N, Q, Lazy;
int fath[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

struct LeftistNode {
    int val;    //局部：原始权值+单人修改    全局：原始权值+单人修改+集体修改
    int dis, ls, rs, fath;
} node[MAX_N << 1]; //局部左偏树：1 ~ N  全局左偏树：N+1 ~ N+N
struct LeftistTree {
    int root;
    int lazy;   //集体修改的标记，打在树上不下传
    int count;  //节点数量

    int merge(int i, int j) {
        if (!i || !j) {
            return i + j;
        }
        if (node[i].val < node[j].val) {
            swap(i, j);
        }
        node[i].rs = merge(node[i].rs, j);
        node[node[i].rs].fath = i;
        if (node[node[i].ls].dis < node[node[i].rs].dis) {
            swap(node[i].ls, node[i].rs);
        }
        node[i].dis = node[node[i].rs].dis + 1;
        return i;
    }
    void insert(int i) {
        count ++;
        node[i].dis = 1;
        node[i].ls = 0;
        node[i].rs = 0;
        node[i].fath = 0;
        root = merge(root, i);
    }
    void erase(int i) {
        count --;
        if (node[i].fath == 0) {
            root = merge(node[i].ls, node[i].rs);
            node[root].fath = 0;
            return;
        }
        int f = node[i].fath;
        int t = merge(node[i].ls, node[i].rs);
        (i == node[f].ls ? node[f].ls : node[f].rs) = t;
        node[t].fath = f;
        while (f) {
            if (node[node[f].ls].dis < node[node[f].rs].dis) {
                swap(node[f].ls, node[f].rs);
            }
            if (node[f].dis != node[node[f].rs].dis + 1) {
                node[f].dis = node[node[f].rs].dis + 1;
            } else {
                break;
            }
        }
    }
    void reset_lazy(int lz) {
        queue<int> q;
        q.push(root);
        while (q.size()) {
            int i = q.front();
            q.pop();
            node[i].val += lazy - lz;
            if (node[i].ls) {
                q.push(node[i].ls);
            }
            if (node[i].rs) {
                q.push(node[i].rs);
            }
        }
        lazy = lz;
    }
    void join(LeftistTree &t) {
        root = merge(root, t.root);
        count += t.count;
        t.root = 0;
        t.count = 0;
    }
} loc[MAX_N], glo;

void U() {
    int x, y;
    scanf("%d%d", &x, &y);
    x = get_fath(x);
    y = get_fath(y);
    if (x == y) {
        return;
    }
    if (loc[x].count < loc[y].count) {
        swap(x, y);
    }
    int topx = loc[x].root;
    int topy = loc[y].root;
    loc[y].reset_lazy(loc[x].lazy);
    loc[x].join(loc[y]);
    fath[y] = x;
    int top = loc[x].root;
    glo.erase(top == topx ? topy + N : topx + N);
}
void A1() {
    int x, v;
    scanf("%d%d", &x, &v);
    int y = get_fath(x);
    int t = loc[y].root;
    glo.erase(t + N);
    loc[y].erase(x);
    node[x].val += v;
    node[x + N].val += v;
    loc[y].insert(x);
    t = loc[y].root;
    node[t + N].val = node[t].val + loc[y].lazy;
    glo.insert(t + N);
}
void A2() {
    int x, v;
    scanf("%d%d", &x, &v);
    int y = get_fath(x);
    int t = loc[y].root;
    glo.erase(t + N);
    loc[y].lazy += v;
    node[t + N].val = node[t].val + loc[y].lazy;
    glo.insert(t + N);
}
void A3() {
    int v;
    scanf("%d", &v);
    Lazy += v;
}
void F1() {
    int x;
    scanf("%d", &x);
    int y = get_fath(x);
    int val = node[x].val + loc[y].lazy + Lazy;
    printf("%d\n", val);
}
void F2() {
    int x;
    scanf("%d", &x);
    int y = get_fath(x);
    int t = loc[y].root;
    int val = node[t].val + loc[y].lazy + Lazy;
    printf("%d\n", val);
}
void F3() {
    int t = glo.root - N;
    int y = get_fath(t);
    int val = node[t].val + loc[y].lazy + Lazy;
    printf("%d\n", val);
}

int main() {
    scanf("%d", &N);
    for (int i = 1, x; i <= N; i ++) {
        scanf("%d", &x);
        fath[i] = i;
        node[i].val = x;
        node[i].dis = 1;
        loc[i].root = i;
        loc[i].count = 1;
        node[i + N].val = x;
        node[i + N].dis = 1;
        glo.root = glo.merge(glo.root, i + N);
    }
    glo.count = N;
    scanf("%d", &Q);
    while (Q --) {
        char op[5];
        scanf("%s", op);
        if (op[0] == 'U') {
            U();
        } else if (op[0] == 'A') {
            if (op[1] == '1') {
                A1();
            } else if (op[1] == '2') {
                A2();
            } else {
                A3();
            }
        } else {
            if (op[1] == '1') {
                F1();
            } else if (op[1] == '2') {
                F2();
            } else {
                F3();
            }
        }
    }
    return 0;
}