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

int N, Q, Lazy;
int fath[MAX_N], lazy[MAX_N], val[MAX_N];
set<pair<int, int>> s[MAX_N], S;

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

void operation_U() {
    int i = read_int();
    int j = read_int();
    i = get_fath(i);
    j = get_fath(j);
    if (i != j) {
        if (s[i].size() < s[j].size()) {
            swap(i, j);
        }
        int k = (-- s[i].end()) -> second;
        S.erase(make_pair(val[k] + lazy[i], k));
        k = (-- s[j].end()) -> second;
        S.erase(make_pair(val[k] + lazy[j], k));
        for (pair<int, int> p: s[j]) {
            val[p.second] += lazy[j] - lazy[i];
            s[i].insert(make_pair(val[p.second], p.second));
        }
        s[j].clear();
        fath[j] = i;
        lazy[j] = 0;
        k = (-- s[i].end()) -> second;
        S.insert(make_pair(val[k] + lazy[i], k));
    }
}

void operation_A1() {
    int i = read_int();
    int v = read_int();
    int j = get_fath(i);
    int k = (-- s[j].end()) -> second;
    S.erase(make_pair(val[k] + lazy[j], k));
    s[j].erase(make_pair(val[i], i));
    val[i] += v;
    s[j].insert(make_pair(val[i], i));
    k = (-- s[j].end()) -> second;
    S.insert(make_pair(val[k] + lazy[j], k));
}

void operation_A2() {
    int i = read_int();
    int v = read_int();
    i = get_fath(i);
    int k = (-- s[i].end()) -> second;
    S.erase(make_pair(val[k] + lazy[i], k));
    lazy[i] += v;
    k = (-- s[i].end()) -> second;
    S.insert(make_pair(val[k] + lazy[i], k));
}

void operation_A3() {
    int v = read_int();
    Lazy += v;
}

void operation_F1() {
    int i = read_int();
    int j = get_fath(i);
    printf("%d\n", val[i] + lazy[j] + Lazy);
}

void operation_F2() {
    int i = read_int();
    i = get_fath(i);
    int vk = (-- s[i].end()) -> first;
    printf("%d\n", vk + lazy[i] + Lazy);
}

void operation_F3() {
    int vk = (-- S.end()) -> first;
    printf("%d\n", vk + Lazy);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        val[i] = read_int();
        fath[i] = i;
        s[i].insert(make_pair(val[i], i));
        S.insert(make_pair(val[i], i));
    }
    Q = read_int();
    while (Q --) {
        char op[5];
        read_string(op);
        // printf("main:: op=%s\n", op);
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