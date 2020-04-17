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

int N, Q, Lazy;  //Lazy记录A3修改

/************************************************************** 带权并查集部分 */
int val[MAX_N];     //=原始权值+A1修改
int fath[MAX_N], lazy[MAX_N];   //并查集维护A2修改，路径压缩时lazy累加

int get_fath(int i) {
    if (fath[i] == 0) {             //诡异的带权并查集
        return i;                   //根节点父亲=0，路径压缩时要注意刹车
    }                               //lazy记录A2修改的数值
    int f = fath[i];
    fath[i] = get_fath(fath[i]);
    lazy[i] += fath[f] ? lazy[f] : 0;
    return fath[i];
}
int get_value_A12(int i) {   //查询原始权值+A1修改+A2修改，即左偏树里的数值
    int j = get_fath(i);
    return val[i] + lazy[i] + (i == j ? 0 : lazy[j]);
}

/************************************************************** 左偏树部分 */
struct LeftistNode {
    int val, id, lazy;      //左偏树节点的val=原是权值+A1修改+A2修改
    int dis, ls, rs;
} node[MAX_N * 4];
int total_node;
int new_node(int i) {   //i是人的编号，新建并返回一个新的左偏树节点
    int j = ++ total_node;
    node[j].val = get_value_A12(i);
    node[j].id = i;
    node[j].dis = 1;
    return j;
}
struct LeftistTree {
    int root;
    void pushdown(int i) {      //左偏树标记下放
        int lz = node[i].lazy;
        node[i].lazy = 0;
        if (node[i].ls) {
            node[node[i].ls].val += lz;
            node[node[i].ls].lazy += lz;
        }
        if (node[i].rs) {
            node[node[i].rs].val += lz;
            node[node[i].rs].lazy += lz;
        }
    }
    int merge(int i, int j) {   //左偏树合并
        if (!i || !j) {
            return i + j;
        }
        if (node[i].val < node[j].val) {
            swap(i, j);
        }
        pushdown(i);    //就加上这么一句
        node[i].rs = merge(node[i].rs, j);
        if (node[node[i].ls].dis < node[node[i].rs].dis) {
            swap(node[i].ls, node[i].rs);
        }
        node[i].dis = node[node[i].rs].dis + 1;
        return i;
    }
    void insert(int i) {    //将第i个人插入到左偏树中
        root = merge(root, new_node(i));
    }
    void modify(int v) {    //整棵树权值+v
        node[root].val += v;
        node[root].lazy += v;
    }
    int top() {             //返回最大值是哪个人
        while (root && node[root].val != get_value_A12(node[root].id)) {    //删除顶部过期节点
            pushdown(root);
            root = merge(node[root].ls, node[root].rs);
        }
        return node[root].id;
    }
    void join(LeftistTree &t) { //给struct外部调用的合并函数
        root = merge(root, t.root);
        t.root = 0;     //将左偏树t的节点合并到自己，把t清空，保持数据干净
    }
};
LeftistTree loc[MAX_N]; //每群人的左偏树，第i个人在左偏树loc[get_fath(i)]中
LeftistTree glo;        //每群人的最大值，即第loc[i].top()个人，组成的左偏树，

/************************************************************** 题目的操作 */
void U() {  //合并两群人
    int x = read_int();
    int y = read_int();
    x = get_fath(x);
    y = get_fath(y);
    if (x != y) {
        fath[y] = x;
        lazy[y] -= lazy[x];
        loc[x].join(loc[y]);
    }
}
void A1() { //修改一个人
    int x = read_int();
    int v = read_int();
    int y = get_fath(x);
    val[x] += v;
    loc[y].insert(x);
    glo.insert(loc[y].top());
}
void A2() { //修改一群人
    int x = read_int();
    int v = read_int();
    x = get_fath(x);
    lazy[x] += v;
    loc[x].modify(v);
    glo.insert(loc[x].top());
}
void A3() { //修改所有人
    int v = read_int();
    Lazy += v;
}
void F1() { //查询一个人
    int x = read_int();
    int v = get_value_A12(x) + Lazy;
    printf("%d\n", v);
}
void F2() { //查询一群人的最大值
    int x = read_int();
    x = get_fath(x);
    x = loc[x].top();
    int v = get_value_A12(x) + Lazy;
    printf("%d\n", v);
}
void F3() { //查询所有人的最大值
    int x = glo.top();
    int v = get_value_A12(x) + Lazy;
    printf("%d\n", v);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        val[i] = read_int();
        loc[i].insert(i);
        glo.insert(i);
    }
    Q = read_int();
    while (Q --) {
        char op[5];
        read_string(op);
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
        } else if (op[0] == 'F') {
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