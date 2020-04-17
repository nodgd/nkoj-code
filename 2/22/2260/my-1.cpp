#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 100000 + 5;

int N, M, fath[MAX_N];
struct LeftistNode {
    int val, dis, ls, rs;
} node[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int leftist_merge(int i, int j) {
    if (!i || !j) {
        return i + j;
    }
    if (node[i].val < node[j].val) {
        swap(i, j);
    }
    node[i].rs = leftist_merge(node[i].rs, j);
    if (node[node[i].ls].dis < node[node[i].rs].dis) {
        swap(node[i].ls, node[i].rs);
    }
    node[i].dis = node[node[i].rs].dis + 1;
    return i;
}

void fight(int x, int y) {
    x = get_fath(x);
    y = get_fath(y);
    if (x == y) {
        printf("-1\n");
    } else {
        int xx = leftist_merge(node[x].ls, node[x].rs);
        node[x].val >>= 1;
        node[x].dis = 1;
        node[x].ls = 0;
        node[x].rs = 0;
        xx = leftist_merge(xx, x);
        int yy = leftist_merge(node[y].ls, node[y].rs);
        node[y].val >>= 1;
        node[y].dis = 1;
        node[y].ls = 0;
        node[y].rs = 0;
        yy = leftist_merge(yy, y);
        int z = leftist_merge(xx, yy);
        fath[x] = fath[y] = fath[z] = z;
        printf("%d\n", node[z].val);
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        node[i].val = read_int();
        node[i].dis = 1;
        fath[i] = i;
    }
    M = read_int();
    while (M --) {
        int x = read_int();
        int y = read_int();
        fight(x, y);
    }
    return 0;
}