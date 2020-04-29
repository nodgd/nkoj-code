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
const int MAX_M = 600000 + 5;

int N, M, Q;
int ey[MAX_M], enext[MAX_M], elast[MAX_N];

struct SplayNode {
    int son[2], fath, lazy;
} node[MAX_N];
struct LCT {
    inline bool isroot(int i) {
        register int j = node[i].fath;
        return i == node[j].son[0] || i == node[j].son[1];
    }
    inline void pushdown(int i) {
        if (i && node[i].lazy) {
            swap(node[i].son[0], node[i].son[1]);
            node[i].lazy = 0;
            node[node[i].son[0]].lazy ^= 1;
            node[node[i].son[1]].lazy ^= 1;
        }
    }
    void pushdown_all(int i) {
        static int s[MAX_N], top;
        for (top = 0; i = node[i].fath; s[top ++] = i);
        for (; top --; pushdown(s[top]));
    }
    void rotate(int i) {
        int j = node[i].fath;
        int k = node[j].fath;
        int d = i == node[j].son[1];
        isroot(j) ? 0 : node[k].son[j == node[k].son[1]] = i;
        node[i].fath = k;
        node[j].fath = i;
        k = node[i].son[d ^ 1];
        node[k].fath = j;
        node[j].son[d] = k;
        node[i].son[d ^ 1] = j;
    }
    void splay(int i) {
        while (!isroot(i)) {
            int j = node[i].fath;
            int k = node[j].fath;
            if (!isroot(j)) {
                rotate((j == node[k].son[1]) == (i == node[k].son[1]) ? j : i);
            }
            rotate(i);
        }
    }
    void access(int i) {
        pushdown_all(i);
        for (int j = 0; i; j = i, i = node[i].fath) {
            splay(i);
            node[i].son[1] = j;
        }
    }
    void setroot(int i) {
        access(i);
        splay(i);
        node[i].lazy ^= 1;
    }
} tr;

int main() {
    

}
