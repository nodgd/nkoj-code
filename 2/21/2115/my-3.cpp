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
inline void read_string(char* s) {
    *s = read_char();
    while (*s <= ' ') {
        *s = read_char();
    }
    while (*s > ' ') {
        *++ s = read_char();
    }
}

const int MAX_N = 300000 + 5;

int N, Q;
int lazy[MAX_N], Lazy;

struct LeftistTree {
    int fath[MAX_N], count[MAX_N];
    struct LeftistNode {
        int val, dis, ls, rs, fath;
    } node[MAX_N];

    int get_fath(int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    }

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

    void batch_update(int i, int v) {
        queue<int> q;
        q.push(i);
        lazy[i] -= v;
        while (q.size()) {
            int k = q.front();
            q.pop();
            node[k].val += v;
            if (node[k].ls) {
                q.push(node[k].ls);
            }
            if (node[k].rs) {
                q.push(node[k].rs);
            }
        }
    }

    int erase(int i) {
        int j = merge(node[i].ls, node[i].rs);
        int k = node[i].fath;
        if (!j && !k) {
            return 0;
        }
        if (j) {
            node[j].fath = k;
            if (k == 0) {
                fath[i] = fath[j] = j;
                count[j] = count[i] - 1;
            }
        }
        if (k) {
            count[get_fath(i)] --;
            (i == node[k].ls ? node[k].ls : node[k].rs) = j;
            while (k) {
                if (node[node[k].ls].dis < node[node[k].rs].dis) {
                    swap(node[k].ls, node[k].rs);
                }
                if (node[k].dis != node[node[k].rs].dis + 1) {
                    node[k].dis = node[node[k].rs].dis + 1;
                    k = node[k].fath;
                } else {
                    break;
                }
            }
        }
        node[i].dis = 1;
        node[i].ls = node[i].rs = node[i].fath = 0;
        return get_fath(i);
    }

    int insert(int root, int i) {
        node[i].dis = 1;
        node[i].ls = 0;
        node[i].rs = 0;
        node[i].fath = 0;
        int j = merge(root, i);
        fath[root] = fath[i] = j;
        count[j] = count[root] + 1;
        return j;
    }

    int modify(int i, int v) {
        if (i == get_fath(i) && count[i] == 1) {
            node[i].val += v;
            return i;
        }
        erase(i);
        int j = get_fath(i);
        node[i].val += v;
        return i == j ? i : insert(j, i);
    }
} A, B;

void operation_U() {
    int i = read_int();
    int j = read_int();
    i = A.get_fath(i);
    j = A.get_fath(j);
    if (i == j) {
        return;
    }
    if (A.count[i] < A.count[j]) {
        swap(i, j);
    }
    A.batch_update(j, lazy[j] - lazy[i]);
    if (A.node[i].val < A.node[j].val) {
        swap(i, j);
    }
    B.erase(j);
    A.fath[j] = i;
    A.count[i] += A.count[j];
    A.merge(i, j);
}

void operation_A1() {
    int i = read_int();
    int v = read_int();
    int j = A.get_fath(i);
    int k = A.modify(i, v);
    lazy[k] = lazy[j];
    if (j != k) {
        B.node[k].val = A.node[k].val + lazy[k];
        B.insert(B.get_fath(j), k);
        B.erase(j);
    } else if (j == i) {
        B.modify(i, v);
    }
}

void operation_A2() {
    int i = read_int();
    int v = read_int();
    int j = A.get_fath(i);
    B.modify(j, v);
    lazy[j] += v;
}

void operation_A3() {
    int v = read_int();
    Lazy += v;
}

void operation_F1() {
    int i = read_int();
    int j = A.get_fath(i);
    int res = A.node[i].val + lazy[j] + Lazy;
    printf("%d\n", res);
}

void operation_F2() {
    int i = read_int();
    i = A.get_fath(i);
    int res = B.node[i].val + Lazy;
    printf("%d\n", res);
}

void operation_F3() {
    int i = B.get_fath(1);
    int res = B.node[i].val + Lazy;
    printf("%d\n", res);
}

int main() {
    N = read_int();
    for (int i = 1, r = 0; i <= N; i ++) {
        A.fath[i] = i;
        A.count[i] = 1;
        B.fath[i] = i;
        B.count[i] = 1;
        A.node[i].val = read_int();
        A.node[i].dis = 1;
        B.node[i].val = A.node[i].val;
        B.node[i].dis = 1;
        r = B.insert(r, i);
    }
    Q = read_int();
    while (Q --) {
        char op[5];
        read_string(op);
        if (op[0] == 'U') {
            operation_U();
        } else if (op[0] == 'A' && op[1] == '1') {
            operation_A1();
        } else if (op[0] == 'A' && op[1] == '2') {
            operation_A2();
        } else if (op[0] == 'A' && op[1] == '3') {
            operation_A3();
        } else if (op[0] == 'F' && op[1] == '1') {
            operation_F1();
        } else if (op[0] == 'F' && op[1] == '2') {
            operation_F2();
        } else if (op[0] == 'F' && op[1] == '3') {
            operation_F3();
        }
    }
    return 0;
}