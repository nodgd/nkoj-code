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

const int MAX_N = 300000 + 5;

int N, M;
int fath[MAX_N], dead[MAX_N];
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
    if (node[i].val > node[j].val) {
        swap(i, j);
    }
    node[i].rs = leftist_merge(node[i].rs, j);
    if (node[node[i].ls].dis < node[node[i].rs].dis) {
        swap(node[i].ls, node[i].rs);
    }
    node[i].dis = node[node[i].rs].dis + 1;
    return i;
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
        char op = read_char();
        while (op < 'A') {
            op = read_char();
        }
        if (op == 'M') {
            int x = read_int();
            int y = read_int();
            if (dead[x] || dead[y]) {
                continue;
            }
            x = get_fath(x);
            y = get_fath(y);
            int z = leftist_merge(x, y);
            fath[x] = z;
            fath[y] = z;
        } else {
            int x = read_int();
            if (dead[x]) {
                printf("0\n");
            } else {
                x = get_fath(x);
                printf("%d\n", node[x].val);
                int y = leftist_merge(node[x].ls, node[x].rs);
                fath[x] = y;
                fath[y] = y;
                dead[x] = 1;
            }
        }
    }
    return 0;
}