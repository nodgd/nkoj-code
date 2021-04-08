#include <bits/stdc++.h>
#include <ext/rope>

using namespace std;
using namespace __gnu_cxx;

const int MAX_N = 200000 + 5;

int N;
char a[MAX_N], b[MAX_N];

//无解
void gen0() {
    while (1) {
        for (int i = 1; i <= N; i ++) {
            a[i] = rand() % 2 + '0';
            b[i] = rand() % 2 + '0';
        }
        int c0 = 0, c3 = 0;
        for (int i = 2; i <= N; i += 2) {
            c0 += a[i - 1] == '0' && a[i] == '0';
            c3 += a[i - 1] == '1' && a[i] == '1';
            c0 -= b[i - 1] == '0' && b[i] == '0';
            c3 -= b[i - 1] == '1' && b[i] == '1';
        }
        if (c0 || c3) break;
    }
}

//全00 或者 全11
void gen1(int v) {
    for (int i = 1; i <= N; i ++) {
        a[i] = '0' + v;
        b[i] = '0' + v;
    }
}

//00和11 随机打乱
void gen2() {
    static int p[MAX_N];
    for (int i = 1; i <= N >> 1; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        p[i] = p[j], p[j] = i;
    }
    for (int i = 2; i <= N; i += 2) {
        int v = rand() % 2;
        int j = p[i >> 1] << 1;
        a[i - 1] = a[i] = '0' + v;
        b[j - 1] = b[j] = '0' + v;
    }
}

//全是01或者全是10，单调串
void gen3(int va, int vb) {
    for (int i = 2; i <= N; i += 2) {
        a[i - 1] = '0' + va / 2, a[i] = '0' + va % 2;
        b[i - 1] = '0' + vb / 2, b[i] = '0' + vb % 2;
    }
}

//全是01或者10，随机
void gen4() {
    for (int i = 2; i <= N; i += 2) {
        a[i] = rand() % 2 + '0';
        a[i - 1] = a[i] ^ 1;
        b[i] = rand() % 2 + '0';
        b[i - 1] = b[i] ^ 1;
    }
}

//生成卡hash的串
void gen5(int va, int vb) {
    N = 1 << 31 - __builtin_clz(N);
    a[1] = '0' + va;
    b[1] = '0' + vb;
    for (int i = 2, j = 1; i <= N; i ++) {
        if (i > j << 1) j <<= 1;
        a[i] = a[i - j] ^ 1;
        b[i] = b[i - j] ^ 1;
    }
}

//操作次数==K
void gen6(int K) {
    for (int i = 1; i <= N; i ++) {
        a[i] = rand() % 2 + '0';
        b[i] = a[i];
    }
    rope<char> A0, A1;
    A0 = b + 1;
    reverse(b + 1, b + 1 + N);
    A1 = b + 1;
    for (int i = 1; i <= K; i ++) {
        int p = (rand() << 15 | rand()) % N + 1;
        p += p & 1;
        rope<char> t0 = A0.substr(0, p);
        rope<char> t1 = A1.substr(N - p, p);
        A0.replace(0, p, t1);
        A1.replace(N - p, p, t0);
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = A0[i - 1];
    }
}

//开头结尾都不需要额外操作的串
void gen7() {
    for (int i = 1, j; i <= N >> 1; i ++) {
        int v = rand() % 4;
        do j = (rand() << 15 | rand()) % (N >> 1) + 1 << 1;
        while (a[j]);
        a[j - 1] = '0' + v / 2, a[j] = '0' + v % 2;
        do j = (rand() << 15 | rand()) % (N >> 1) + 1 << 1;
        while (b[j]);
        b[j - 1] = '0' + v % 2, b[j] = '0' + v / 2;
    }
}

//开头(ty=1)或者结尾(ty=0) 需要操作的串
void gen8(int ty) {
    while (1) {
        for (int i = 1, j; i <= N >> 1; i ++) {
            int v = rand() % 4;
            do j = (rand() << 15 | rand()) % (N >> 1) + 1 << 1;
            while (a[j]);
            a[j - 1] = '0' + v / 2, a[j] = '0' + v % 2;
            if ((v == 1 || v == 2) && rand() % 2) v ^= 3;
            do j = (rand() << 15 | rand()) % (N >> 1) + 1 << 1;
            while (b[j]);
            b[j - 1] = '0' + v / 2, b[j] = '0' + v % 2;
        }
        int c[4] = {};
        for (int i = 2; i <= N; i += 2) {
            c[a[i - 1] - '0' << 1 | a[i] - '0'] ++;
            c[b[i - 1] - '0' | b[i] - '0' << 1] --;
        }
        int c1 = c[1], ok = 0;
        if (c1) {
            c[1] = c[2] = 0;
            for (int i = 2; i <= N; i += 2) {
                c[a[i - 1] - '0' << 1 | a[i] - '0'] ++;
                if (c1 - c[1] + c[2] == 0) {
                    ok = 1;
                    break;
                }
            }
            if (ok == ty) break;
        }
        for (int i = 1; i <= N; i ++) a[i] = b[i] = 0;
    }
}

//极限操作 ty=1随机起点 ty=0固定起点 ty=2构造生成
void gen9(int ty) {
    if (ty == 2) {
        for (int i = 2; i <= N; i += 2) {
            a[i - 1] = '0', a[i] = '1';
        }
        b[1] = '1', b[2] = '0';
        for (int i = 4; i <= N; i += 2) {
            b[i] = b[i - 3], b[i - 1] = b[i - 2];
        }
        return;
    }
    assert(N <= 20);
    for (int i = 2; i <= N; i += 2) {
        a[i - 1] = '0' + rand() % 2 * ty;
        a[i] = a[i - 1] ^ 1;
    }
    auto str2num = [] (const char s[]) {
        int x = 0;
        for (int i = 0; i < N; i ++) {
            x |= s[i + 1] - '0' << i;
        }
        return x;
    };
    auto num2str = [] (int x, char s[]) {
        for (int i = 0; i < N; i ++) {
            s[i + 1] = '0' + (x >> i & 1);
        }
    };
    static char c[MAX_N];
    static int dis[1 << 20 | 5];
    queue<int> q;
    for (int x = 0; x < 1 << N; x ++) {
        dis[x] = 1e9;
    }
    int s = str2num(a), md = 0;
    dis[s] = 0, q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        md = dis[u];
        for (int p = 2; p <= N; p += 2) {
            num2str(u, c);
            reverse(c + 1, c + p + 1);
            int v = str2num(c);
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    fprintf(stderr, "N=%d, md=%d\n", N, md);
    do s = (rand() << 15 | rand()) % (1 << N);
    while (dis[s] != md);
    num2str(s, b);
}

//输出并清空
void write(int p, int q) {
    static char fn[100];
    sprintf(fn, "data/data%d-%02d.in", p, q);
    printf("%s\n", fn);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%s\n%s\n", a + 1, b + 1);
    fclose(f);
    for (int i = 1; i <= N; i ++) a[i] = b[i] = 0;
}

void gen_all() {
    //子任务1
    int p = 1, q = 0;
    N = 20, gen0(), write(p, ++ q);//无解
    N = 20, gen0(), write(p, ++ q);//无解
    N = 20, gen1(0), write(p, ++ q);//全00
    N = 20, gen1(1), write(p, ++ q);//全11
    N = 20, gen2(), write(p, ++ q);//全00,11，打乱
    N = 20, gen2(), write(p, ++ q);//全00,11，打乱
    N = 20, gen3(1, 1), write(p, ++ q);//单调串
    N = 20, gen3(2, 1), write(p, ++ q);//单调串
    N = 20, gen3(1, 2), write(p, ++ q);//单调串
    N = 20, gen3(2, 2), write(p, ++ q);//单调串
    N = 20, gen4(), write(p, ++ q);//全01,10，随机
    N = 20, gen4(), write(p, ++ q);//全01,10，随机
    N = 20, gen4(), write(p, ++ q);//全01,10，随机
    N = 20, gen4(), write(p, ++ q);//全01,10，随机
    N = 16, gen5(0, 0), write(p, ++ q);//卡hash串
    N = 16, gen5(1, 0), write(p, ++ q);//卡hash串
    N = 16, gen5(0, 1), write(p, ++ q);//卡hash串
    N = 16, gen5(1, 1), write(p, ++ q);//卡hash串
    N = 20, gen6(3), write(p, ++ q);//操作K次
    N = 20, gen6(3), write(p, ++ q);//操作K次
    N = 20, gen7(), write(p, ++ q);//开头结尾不需要操作
    N = 20, gen7(), write(p, ++ q);//开头结尾不需要操作
    N = 20, gen8(1), write(p, ++ q);//开头操作
    N = 20, gen8(1), write(p, ++ q);//开头操作
    N = 20, gen8(1), write(p, ++ q);//开头操作
    N = 20, gen8(0), write(p, ++ q);//结尾操作
    N = 20, gen8(0), write(p, ++ q);//结尾操作
    N = 20, gen8(0), write(p, ++ q);//结尾操作
    N = 18, gen9(0), write(p, ++ q);//固定起点极限操作
    N = 20, gen9(1), write(p, ++ q);//随机起点极限操作

    //子任务2
    p = 2, q = 0;
    N = 4000, gen1(0), write(p, ++ q);//全00
    N = 4000, gen1(1), write(p, ++ q);//全11
    N = 4000, gen3(1, 1), write(p, ++ q);//单调串
    N = 4000, gen3(2, 2), write(p, ++ q);//单调串
    N = 2048, gen5(0, 0), write(p, ++ q);//卡hash串
    N = 2048, gen5(1, 1), write(p, ++ q);//卡hash串
    N = 4000, gen6(0), write(p, ++ q);//操作K次
    N = 4000, gen6(1), write(p, ++ q);//操作K次
    N = 4000, gen6(1), write(p, ++ q);//操作K次
    N = 4000, gen6(2), write(p, ++ q);//操作K次
    N = 4000, gen6(2), write(p, ++ q);//操作K次
    N = 4000, gen6(3), write(p, ++ q);//操作K次
    N = 4000, gen6(3), write(p, ++ q);//操作K次
    N = 4000, gen6(3), write(p, ++ q);//操作K次
    N = 4000, gen6(3), write(p, ++ q);//操作K次
    N = 4000, gen6(3), write(p, ++ q);//操作K次

    //子任务3 (依赖 子任务2)
    p = 3, q = 0;
    N = 4000, gen0(), write(p, ++ q);//无解
    N = 4000, gen0(), write(p, ++ q);//无解
    N = 4000, gen2(), write(p, ++ q);//全00,11，打乱
    N = 4000, gen2(), write(p, ++ q);//全00,11，打乱
    N = 4000, gen3(2, 1), write(p, ++ q);//单调串
    N = 4000, gen3(1, 2), write(p, ++ q);//单调串
    N = 4000, gen4(), write(p, ++ q);//全01,10，随机
    N = 4000, gen4(), write(p, ++ q);//全01,10，随机
    N = 4000, gen4(), write(p, ++ q);//全01,10，随机
    N = 4000, gen4(), write(p, ++ q);//全01,10，随机
    N = 2048, gen5(1, 0), write(p, ++ q);//卡hash串
    N = 2048, gen5(0, 1), write(p, ++ q);//卡hash串
    N = 4000, gen7(), write(p, ++ q);//开头结尾不需要操作
    N = 4000, gen7(), write(p, ++ q);//开头结尾不需要操作
    N = 4000, gen8(1), write(p, ++ q);//开头操作
    N = 4000, gen8(1), write(p, ++ q);//开头操作
    N = 4000, gen8(1), write(p, ++ q);//开头操作
    N = 4000, gen8(1), write(p, ++ q);//开头操作
    N = 4000, gen8(0), write(p, ++ q);//结尾操作
    N = 4000, gen8(0), write(p, ++ q);//结尾操作
    N = 4000, gen8(0), write(p, ++ q);//结尾操作
    N = 4000, gen8(0), write(p, ++ q);//结尾操作

    //子任务4 (依赖 子任务2,3)
    p = 4, q = 0;
    N = 200000, gen0(), write(p, ++ q);//无解
    N = 200000, gen0(), write(p, ++ q);//无解
    N = 200000, gen1(0), write(p, ++ q);//全00
    N = 200000, gen1(1), write(p, ++ q);//全11
    N = 200000, gen2(), write(p, ++ q);//全00,11，打乱
    N = 200000, gen2(), write(p, ++ q);//全00,11，打乱
    N = 200000, gen3(1, 1), write(p, ++ q);//单调串
    N = 200000, gen3(2, 1), write(p, ++ q);//单调串
    N = 200000, gen3(1, 2), write(p, ++ q);//单调串
    N = 200000, gen3(2, 2), write(p, ++ q);//单调串
    N = 200000, gen4(), write(p, ++ q);//全01,10，随机
    N = 200000, gen4(), write(p, ++ q);//全01,10，随机
    N = 200000, gen4(), write(p, ++ q);//全01,10，随机
    N = 200000, gen4(), write(p, ++ q);//全01,10，随机
    N = 131072, gen5(0, 0), write(p, ++ q);//卡hash串
    N = 131072, gen5(1, 0), write(p, ++ q);//卡hash串
    N = 131072, gen5(0, 1), write(p, ++ q);//卡hash串
    N = 131072, gen5(1, 1), write(p, ++ q);//卡hash串
    N = 200000, gen6(3), write(p, ++ q);//操作K次
    N = 200000, gen6(3), write(p, ++ q);//操作K次
    N = 200000, gen7(), write(p, ++ q);//开头结尾不需要操作
    N = 200000, gen7(), write(p, ++ q);//开头结尾不需要操作
    N = 200000, gen8(1), write(p, ++ q);//开头操作
    N = 200000, gen8(1), write(p, ++ q);//开头操作
    N = 200000, gen8(1), write(p, ++ q);//开头操作
    N = 200000, gen8(0), write(p, ++ q);//结尾操作
    N = 200000, gen8(0), write(p, ++ q);//结尾操作
    N = 200000, gen8(0), write(p, ++ q);//结尾操作
    N = 200000, gen6(N), write(p, ++ q);//操作K次
    N = 200000, gen6(N), write(p, ++ q);//操作K次
    N = 200000, gen6(N), write(p, ++ q);//操作K次
    N = 200000, gen9(2), write(p, ++ q);//构造极限操作
}

int main() {
    if (0) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
    } else {
        srand(12345);
    }
    for (int i = 1; i < 1e9; i += rand());

    gen_all();

    fprintf(stderr, "gen_clock=%d\n", clock());
    return 0;
}