#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 800000 + 5;

int N, P, Q;
int a[MAX_N];

void write() {
    Q ++;

    static char fn[100];
    static int c[MAX_N];
    for (int i = 1; i <= N; i ++) {
        c[i] = 0;
    }
    for (int i = 1; i <= N * 4; i ++) {
        assert(1 <= a[i] && a[i] <= N);
        c[a[i]] ++;
        assert(c[a[i]] <= 4);
    }

    sprintf(fn, "data/data%d-%02d.in", P, Q);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N * 4; i ++) {
        fprintf(f, "%d%c", a[i], i < N * 4 ? ' ' : '\n');
    }
    fclose(f);
}
//随机
void gen1() {
    for (int i = 1, j = 1; i <= N * 4; i += 4, j ++) {
        a[i] = a[i + 1] = a[i + 2] = a[i + 3] = j;
    }
    for (int i = 1; i <= N * 4; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(a[i], a[j]);
    }
    write();
}

//小连通块
void gen2() {
    for (int i = 1, j = 1; i <= N * 4; i += 4, j ++) {
        a[i] = a[i + 1] = a[i + 2] = a[i + 3] = j;
    }
    for (int i = 1, t; i <= N; i += t) {
        t = rand() % 10 + 1;
        t = min(t, N - i + 1);
        for (int ii = 1; ii <= t * 4; ii ++) {
            int jj = (rand() << 15 | rand()) % ii + 1;
            int x = (i - 1) * 4 + ii, y = (i - 1) * 4 + jj;
            assert(1 <= x && x <= N * 4);
            assert(1 <= y && y <= N * 4);
            swap(a[x], a[y]);
        }
    }
    write();
}
//胡乱构造
void gen3() {
    static int b[MAX_N][4];
    for (int i = 1, k = 1; i <= N; i ++) {
        for (int j = 0; j < 4; j ++) {
            b[i][j] = k ++;
        }
        for (int j = 0; j < 4; j ++) {
            int l = rand() % (j + 1);
            swap(b[i][j], b[i][l]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(b[i][0], b[j][0]);
        j = (rand() << 15 | rand()) % i + 1;
        swap(b[i][3], b[j][3]);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 4; j ++) {
            a[b[i][j]] = i;
        }
    }
    write();
}
//胡乱构造2: 无自环
void gen4() {
    static int c[MAX_N];
    for (int i = 1; i <= N; i ++) {
        c[i] = 0;
    }
    for (int i = 1, t = 0; i <= N * 2; i ++) {
        int j, k;
        do {
            j = (rand() << 15 | rand()) % N + 1;
        } while (c[j] > t);
        c[j] ++, a[i] = j;
        do {
            j = (rand() << 15 | rand()) % N + 1;
        } while (c[j] > t);
        c[j] ++, a[N * 4 + 1 - i] = j;
        if (i * 2 % N == 0) t ++;
    }
    write();
}

int main() {
    srand(12345);
    for (int i = 1; i <= 1e9; i += rand());

    //子任务1: n<=6
    P ++, Q = 0;
    N = 6;
    gen1(), gen1(), gen2(), gen3(), gen4();
    
    //子任务2: n<=100
    P ++, Q = 0;
    N = 100;
    gen1(), gen1(), gen2(), gen3(), gen4();

    //子任务3: n<=3000
    P ++, Q = 0;
    N = 3000;
    gen1(), gen1(), gen2(), gen3(), gen4();
    
    //子任务4: n<=200000
    P ++, Q = 0;
    N = 200000;
    gen1(), gen1(), gen2(), gen3(), gen4();

    return 0;
}