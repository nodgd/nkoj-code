#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

mt19937 Rand;
int N;
int a[MAX_N], b[MAX_N];
int fath[MAX_N];

// ty=1 随机
// ty=2 链
// ty=3 菊花图
// ty=4 高二叉树
// ty=5 枢纽
void gen_tree(int ty) {
    vector<int> p;
    p.push_back(1);
    for (int i = 2, j; i <= N; i ++) {
        if (ty == 1) j = Rand() % (i - 1) + 1;
        if (ty == 2) j = i - 1;
        if (ty == 3) j = 1;
        if (ty == 4 && (~i & 1)) {
            int k = Rand() % p.size();
            j = p[k];
            p[k] = p.back();
            p.pop_back();
            p.push_back(i);
            p.push_back(i + 1);
        }
        if (ty == 5) j = Rand() % 1000 == 0 ? 1 : i - 1;
        fath[i] = j;
    }
}

// ty=0 初始=~目标
// ty=1 初始=目标
// ty=2 初始颜色全相同
// ty=3 目标颜色全相同
// ty=4 初始=目标 颜色全相同
// ty=5 初始颜色相邻节点都不同
// ty=6 目标颜色相邻节点都不同
// ty=7 初始=目标 颜色相邻节点都不同
// ty=8 随机
// ty=9 随机模拟
void gen_color(int ty) {
    for (int i = 1; i <= N; i ++) a[i] = Rand() & 1;
    for (int i = 1; i <= N; i ++) b[i] = Rand() & 1;
    if (ty == 2 || ty == 4) {
        for (int i = 2; i <= N; i ++) a[i] = a[1];
    } else if (ty == 3) {
        for (int i = 2; i <= N; i ++) b[i] = b[1];
    }

    if (ty == 5 || ty == 7) {
        for (int i = 2; i <= N; i ++) a[i] = !a[fath[i]];
    }
    if (ty == 6) {
        for (int i = 2; i <= N; i ++) b[i] = !b[fath[i]];
    }
    
    if (ty == 1 || ty == 4 || ty == 7 || ty == 9) {
        for (int i = 1; i <= N; i ++) b[i] = a[i];
    }
    if (ty == 0) {
        for (int i = 1; i <= N; i ++) b[i] = !a[i];
    }

    if (ty == 9) {
        for (int i = 1; i <= N * 100; i ++) {
            int x = Rand() % (N - 1) + 2, y = fath[x];
            if (Rand() & 1) swap(x, y);
            b[x] = b[y];
        }
    }
}



struct Data {
    int n, t, c;
};
vector<Data> da;
void gen_write() {
    static int pid, p[MAX_N];
    static char fn[100];
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    int T = da.size();
    assert(1 <= T && T <= 1e5);
    fprintf(f, "%d\n", T);
    for (auto &d: da) {
        // printf("d={%d,%d,%d}\n", d.n, d.t, d.c);
        N = d.n;
        assert(1 <= N && N <= 1e5);
        gen_tree(d.t);
        gen_color(d.c);
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) fprintf(f, "%d", a[p[i]]);
        fprintf(f, "\n");
        for (int i = 1; i <= N; i ++) fprintf(f, "%d", b[p[i]]);
        fprintf(f, "\n");
        for (int i = 2; i <= N; i ++) fprintf(f, "%d %d\n", p[i], p[fath[i]]);
    }
    fclose(f);
    da.clear();
}

void gen1() {
    printf("gen1\n");
    for (int t = 1; t <= 5; t ++) {
        for (int c = 0; c <= 9; c ++) {
            da.push_back({16, t, c});
        }
    }
    for (int n = 1; n <= 4; n ++) {
        da.push_back({n, 1, 0});
        da.push_back({n, 1, 1});
    }
    for (; da.size() < 100; ) {
        int n = 16;
        int t = Rand() % 5 + 1;
        int c = Rand() % 10;
        da.push_back({n, t, c});
    }
    shuffle(da.begin(), da.end(), Rand);
    gen_write();
}
void gen2() {
    printf("gen2\n");
    int sum_n = 1e6;
    for (int t = 1; t <= 5; t ++) {
        for (int c = 0; c <= 9; c ++) {
            da.push_back({16, t, c});
            sum_n -= 16;
        }
    }
    for (int n = 1; n <= 4; n ++) {
        da.push_back({n, 1, 0});
        da.push_back({n, 1, 1});
        sum_n -= n * 2;
    }
    for (int n = 16; sum_n >= n; ) {
        int t = Rand() % 5 + 1;
        int c = Rand() % 10;
        if (Rand() % 5) c = 8;
        da.push_back({n, t, c});
        sum_n -= n;
    }
    shuffle(da.begin(), da.end(), Rand);
    gen_write();
}
void gen3() {
    printf("gen3\n");
    int sum_n = 1e6;
    for (int t = 1; t <= 5; t ++) {
        for (int c = 0; c <= 9; c ++) {
            da.push_back({16, t, c});
            sum_n -= 16;
        }
    }
    for (int n = 1; n <= 4; n ++) {
        da.push_back({n, 1, 0});
        da.push_back({n, 1, 1});
        sum_n -= n * 2;
    }
    for (int n = 100; sum_n >= n; ) {
        int t = Rand() % 5 + 1;
        int c = Rand() % 10;
        if (Rand() % 5) c = 8;
        da.push_back({n, t, c});
        sum_n -= n;
    }
    shuffle(da.begin(), da.end(), Rand);
    gen_write();
}
void gen4() {
    printf("gen4\n");
    int sum_n = 1e6;
    for (int t = 1; t <= 5; t ++) {
        for (int c = 0; c <= 9; c ++) {
            da.push_back({16, t, c});
            sum_n -= 16;
        }
    }
    for (int n = 1; n <= 4; n ++) {
        da.push_back({n, 1, 0});
        da.push_back({n, 1, 1});
        sum_n -= n * 2;
    }
    for (int n = 1e5; sum_n >= n; ) {
        int t = Rand() % 5 + 1;
        int c = Rand() % 10;
        if (Rand() % 5) c = 8;
        da.push_back({n, t, c});
        sum_n -= n;
    }
    for (int n = 1000; sum_n >= n; ) {
        int t = Rand() % 5 + 1;
        int c = Rand() % 10;
        if (Rand() % 5) c = 8;
        da.push_back({n, t, c});
        sum_n -= n;
    }
    for (int n = 16; sum_n >= n; ) {
        int t = Rand() % 5 + 1;
        int c = Rand() % 10;
        if (Rand() % 5) c = 8;
        da.push_back({n, t, c});
        sum_n -= n;
    }
    shuffle(da.begin(), da.end(), Rand);
    gen_write();
}

void judge() {
    static char cmd[1000];
    system("g++ std.cpp -o std.exe -O2 -Wl,--stack=262144000");
    int sum_t = 0;
    for (int p = 1; p <= 4; p ++) {
        sprintf(cmd, "std.exe < data/%d.in > data/%d.ans", p, p);
        int t = clock();
        system(cmd);
        t = clock() - t;
        printf("p=%d, t=%d\n", p, t);
        sum_t += t;
    }
    printf("sum_t=%d\n", sum_t);
}

int main() {
    Rand.seed(20220210);
    gen1();
    gen2();
    gen3();
    gen4();
    judge();
    return 0;
}