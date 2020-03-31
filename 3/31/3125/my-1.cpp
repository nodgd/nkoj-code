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
const int MAX_LEFTIST = 6000000 + 5;

int N, M, lastans;
int total_node, root[MAX_N << 1];
struct LeftistNode {
    int val, dis, ls, rs;
} node[MAX_LEFTIST];

int merge(int i, int j) {
    if (!i || !j) {
        return i + j;
    }
    if (node[i].val < node[j].val) {
        swap(i, j);
    }
    int k = ++ total_node;
    node[k] = node[i];
    node[k].rs = merge(node[k].rs, j);
    if (node[node[k].ls].dis < node[node[k].rs].dis) {
        swap(node[k].ls, node[k].rs);
    }
    node[k].dis = node[node[k].rs].dis + 1;
    return k;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        node[i].val = read_int();
        node[i].dis = 1;
        root[i] = i;
    }
    total_node = N;
    for (int k = 1; k <= M; k ++){
        int op = read_int();
        int i = read_int() ^ lastans;
        int j = read_int() ^ lastans;
        if (op == 1) {
            int a = root[i], b = root[j];
            printf("%d %d\n", node[a].val, node[b].val);
            lastans = node[b].val;
            if (node[a].val != node[b].val) {
                int c = ++ total_node;
                node[c].val = node[a].val >> 1;
                node[c].dis = 1;
                a = merge(node[a].ls, node[a].rs);
                a = merge(a, c);
                c = ++ total_node;
                node[c].val = node[b].val >> 1;
                node[c].dis = 1;
                b = merge(node[b].ls, node[b].rs);
                b = merge(b, c);
            }
            root[N + k] = merge(a, b);
        } else {
            int a = root[i], b = ++ total_node;
            printf("%d\n", node[a].val);
            lastans = node[a].val;
            node[b].val = node[a].val + j;
            node[b].dis = 1;
            a = merge(node[a].ls, node[a].rs);
            root[N + k] = merge(a, b);
        }
    }
    return 0;
}